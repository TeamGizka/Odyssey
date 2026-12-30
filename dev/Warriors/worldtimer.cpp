#include "exobase.h"
#include "worldtimer.h"

const unsigned long CWorldTimer::MIN_YEAR = 0;
const unsigned long CWorldTimer::DEFAULT_YEAR = 0;
const unsigned long CWorldTimer::MAX_YEAR = 1400;
const unsigned long CWorldTimer::MIN_MONTH = 0;
const unsigned long CWorldTimer::DEFAULT_MONTH = 0;
const unsigned long CWorldTimer::MAX_MONTH = 11;
const unsigned long CWorldTimer::MIN_DAY = 0;
const unsigned long CWorldTimer::DEFAULT_DAY = 0;
const unsigned long CWorldTimer::MAX_DAY = 28;
const unsigned long CWorldTimer::MIN_HOUR = 0;
const unsigned long CWorldTimer::DEFAULT_HOUR = 0;
const unsigned long CWorldTimer::MAX_HOUR = 10000;
const unsigned long CWorldTimer::MIN_MINUTE = 0;
const unsigned long CWorldTimer::DEFAULT_MINUTE = 0;
const unsigned long CWorldTimer::MAX_MINUTE = 59;
const unsigned long CWorldTimer::MIN_SECOND = 0;
const unsigned long CWorldTimer::DEFAULT_SECOND = 0;
const unsigned long CWorldTimer::MAX_SECOND = 59;
const unsigned long CWorldTimer::MIN_MILLISECOND = 0;
const unsigned long CWorldTimer::DEFAULT_MILLISECOND = 0;
const unsigned long CWorldTimer::MAX_MILLISECOND = 999;
const unsigned long CWorldTimer::DAWNSTART = 6;
const unsigned long CWorldTimer::DAWNEND = 7;
const unsigned long CWorldTimer::DUSKSTART = 17;
const unsigned long CWorldTimer::DUSKEND = 18;
const unsigned long CWorldTimer::MONTHS_IN_YEAR = 12;
const unsigned long CWorldTimer::DAYS_IN_MONTH = 28;
const unsigned long CWorldTimer::DAYS_IN_YEAR = 336;
const unsigned long CWorldTimer::HOURS_IN_DAY = 10000;
const unsigned long CWorldTimer::SECONDS_IN_MINUTE = 60;
const unsigned long CWorldTimer::SECONDS_IN_HOUR = 3600;
const unsigned long CWorldTimer::MILLISECONDS_IN_SECOND = 1000;
const unsigned long CWorldTimer::MILLISECONDS_IN_MINUTE = 60000;
const unsigned long CWorldTimer::MICROSECONDS_IN_MILLISECOND = 1000;
const unsigned long CWorldTimer::WORLD_TIME_INVALID = (unsigned long)-2;

// PC 0x004A5FC0
CWorldTimer::CWorldTimer()
{
    m_nSnapshotTime = 0;
    m_nPreviousSnapshotTime = 0;
    m_bFixedSnapshotRate = FALSE;
    m_nFixedSnapshotRate = FALSE;
    m_nMinutesPerHour = 60;
    m_nSecondsPerDay = (MAX_HOUR * SECONDS_IN_MINUTE) * m_nMinutesPerHour;
    m_nMillisecondsPerDay = m_nSecondsPerDay * MILLISECONDS_IN_SECOND;
    m_nSnapshotTime = g_pExoBase->GetExoTimers()->GetHighResolutionTimer();
    m_nLastTimer = m_nSnapshotTime;
    m_nPreviousSnapshotTime = m_nSnapshotTime;
    SetWorldTime(DEFAULT_YEAR, DEFAULT_MONTH, DEFAULT_DAY, DEFAULT_HOUR, DEFAULT_MINUTE, DEFAULT_SECOND, 0, FALSE);
    m_bPaused = FALSE;
}
//

void CWorldTimer::SetFixedSnapshotRate(BOOL bFixed, int nRate)
{
    m_nSnapshotTime = 0;
    m_nPreviousSnapshotTime = 0;
    m_bFixedSnapshotRate = bFixed;
    m_nFixedSnapshotRate = nRate;
}

void CWorldTimer::SetMinutesPerHour(unsigned char nMinutesPerHour)
{
    m_nMinutesPerHour = nMinutesPerHour;
    if (nMinutesPerHour == 0)
    {
        m_nMinutesPerHour = 1;
    }
    m_nSecondsPerDay = (MAX_HOUR * SECONDS_IN_MINUTE) * m_nMinutesPerHour;
    m_nMillisecondsPerDay = m_nSecondsPerDay * MILLISECONDS_IN_SECOND;
}

void CWorldTimer::SetWorldTime(unsigned long nYear, unsigned long nMonth, unsigned long nDay, unsigned long nHour,
                               unsigned long nMinute, unsigned long nSecond, unsigned long nMillisecond, BOOL bUpdateSnapshot)
{
    unsigned long nCalendarDay = ConvertToCalendarDay(nYear, nMonth, nDay);
    unsigned long nTimeOfDay = ConvertToTimeOfDay(nHour, nMinute, nSecond, nMillisecond);
    SetWorldTime(nCalendarDay, nTimeOfDay, bUpdateSnapshot);
}

CWorldTimer::~CWorldTimer()
{
}

// PC 0x004A5680
void CWorldTimer::SetSnapshotTime(float fScale)
{
    unsigned __int64 nSnapshotTime = m_nSnapshotTime;
    m_nPreviousSnapshotTime = nSnapshotTime;
    if (!m_bFixedSnapshotRate)
    {
        unsigned __int64 nTimer = g_pExoBase->GetExoTimers()->GetHighResolutionTimer();
        if (fScale == 1.0f)
        {
            m_nSnapshotTime += nTimer - m_nLastTimer;
        }
        else
        {
            m_nSnapshotTime += (nTimer - m_nLastTimer) * (unsigned __int64)(fScale * 1000000.0f) / 1000000;
        }
        m_nLastTimer = nTimer;
    }
    else
    {
        m_nSnapshotTime = nSnapshotTime + 1000000 / m_nFixedSnapshotRate;
    }
}

// PC 0x004A5750
unsigned __int64 CWorldTimer::GetSnapshotTime()
{
    return m_nSnapshotTime;
}

// PC 0x004A5760
unsigned __int64 CWorldTimer::GetSnapshotTimeDifference()
{
    return m_nSnapshotTime - m_nPreviousSnapshotTime;
}

// PC 0x004A5770
unsigned long CWorldTimer::ConvertToCalendarDay(unsigned long nYear, unsigned long nMonth, unsigned long nDay)
{
    unsigned long nCalendarDay;
    if (nYear <= MAX_YEAR)
    {
        nCalendarDay = DAYS_IN_YEAR * nYear;
    }
    else
    {
        nCalendarDay = DAYS_IN_YEAR * DEFAULT_YEAR;
    }
    if (nMonth >= MIN_MONTH && nMonth <= MAX_MONTH)
    {
        nCalendarDay += DAYS_IN_MONTH * nMonth;
    }
    if (nDay >= MIN_DAY && nDay <= MAX_DAY)
    {
        nCalendarDay += nDay;
    }
    return nCalendarDay;
}

// PC 0x004A57C0
unsigned long CWorldTimer::ConvertToTimeOfDay(unsigned long nHour, unsigned long nMinute, unsigned long nSecond,
                                              unsigned long nMillisecond)
{
    unsigned long nTimeOfDay;
    if (nHour <= MAX_HOUR)
    {
        nTimeOfDay = MILLISECONDS_IN_MINUTE * nHour * m_nMinutesPerHour;
    }
    else
    {
        nTimeOfDay = MILLISECONDS_IN_MINUTE * DEFAULT_HOUR * m_nMinutesPerHour;
    }
    if (nMinute <= MAX_MINUTE)
    {
        nTimeOfDay += MILLISECONDS_IN_MINUTE * nMinute;
    }
    if (nSecond <= MAX_SECOND)
    {
        nTimeOfDay += MILLISECONDS_IN_SECOND * nSecond;
    }
    return nTimeOfDay + nMillisecond;
}

void CWorldTimer::ConvertFromCalendarDay(unsigned long nCalendarDay, unsigned long* pnYear, unsigned long* pnMonth, unsigned long* pnDay)
{
    *pnDay = nCalendarDay % DAYS_IN_MONTH;
    *pnMonth = nCalendarDay / DAYS_IN_MONTH % MONTHS_IN_YEAR;
    *pnYear = nCalendarDay / DAYS_IN_MONTH / MONTHS_IN_YEAR;
}

void CWorldTimer::ConvertFromTimeOfDay(unsigned long nTimeOfDay, unsigned long* pnHour, unsigned long* pnMinute, unsigned long* pnSecond, unsigned long* pnMillisecond)
{
    *pnMillisecond = nTimeOfDay % MILLISECONDS_IN_SECOND;
    nTimeOfDay /= MILLISECONDS_IN_SECOND;
    *pnSecond = nTimeOfDay % SECONDS_IN_MINUTE;
    nTimeOfDay /= SECONDS_IN_MINUTE;
    *pnMinute = nTimeOfDay % m_nMinutesPerHour;
    *pnHour = nTimeOfDay / m_nMinutesPerHour;
}

// PC 0x004A5820
void CWorldTimer::SetWorldTime(unsigned long nCalendarDay, unsigned long nTimeOfDay, BOOL bUpdateSnapshot)
{
    if (bUpdateSnapshot == TRUE)
    {
        SetSnapshotTime(1.0f);
    }
    unsigned __int64 nMilliseconds = GetSnapshotTime() / MICROSECONDS_IN_MILLISECOND;
    m_nCalendarDayAdjustment = nCalendarDay - nMilliseconds / m_nMillisecondsPerDay;
    m_nTimeOfDayAdjustment = nTimeOfDay - nMilliseconds % m_nMillisecondsPerDay;
}

unsigned long CWorldTimer::GetTimeDifferenceFromWorldTime(unsigned long nCalendarDay, unsigned long nTimeOfDay)
{
    unsigned long nCurrentCalendarDay;
    unsigned long nCurrentTimeOfDay;
    GetWorldTime(&nCurrentCalendarDay, &nCurrentTimeOfDay);
    unsigned long nCalendarDayRes;
    unsigned long nTimeOfDayRes;
    if (SubtractWorldTimes(nCurrentCalendarDay, nCurrentTimeOfDay, nCalendarDay, nTimeOfDay, &nCalendarDayRes,
                           &nTimeOfDayRes) == WORLD_TIME_INVALID)
    {
        return 0;
    }
    return nTimeOfDayRes;
}

// PC 0x004A5B40
void CWorldTimer::GetWorldTime(unsigned long* pCalendarDay, unsigned long* pTimeOfDay)
{
    unsigned __int64 nSnapshotTime = GetSnapshotTime();
    if (m_bPaused == TRUE)
    {
        *pCalendarDay = m_nPausedCalendarDay;
        *pTimeOfDay = m_nPausedTimeOfDay;
    }
    else
    {
        GetWorldTimeFromSnapshotTime(nSnapshotTime, pCalendarDay, pTimeOfDay);
    }
}

// PC 0x004A5880
void CWorldTimer::GetWorldTimeFromSnapshotTime(unsigned __int64 nSnapshotTime, unsigned long* pCalendarDay,
                                               unsigned long* pTimeOfDay)
{
    unsigned __int64 nMilliseconds = nSnapshotTime / MICROSECONDS_IN_MILLISECOND;
    unsigned __int64 nMsPerDay = m_nMillisecondsPerDay;
    *pCalendarDay = nMilliseconds / nMsPerDay + m_nCalendarDayAdjustment;
    *pTimeOfDay = nMilliseconds % nMsPerDay + m_nTimeOfDayAdjustment;
    if (*pTimeOfDay > 0xFFFFFFFF - m_nMillisecondsPerDay)
    {
        --*pCalendarDay;
        *pTimeOfDay += m_nMillisecondsPerDay;
    }
    if (*pTimeOfDay >= m_nMillisecondsPerDay)
    {
        ++*pCalendarDay;
        *pTimeOfDay -= m_nMillisecondsPerDay;
    }
}

void CWorldTimer::ResetTimer(CWorldTimer* pTimer)
{
    m_bFixedSnapshotRate = pTimer->m_bFixedSnapshotRate;
    m_nFixedSnapshotRate = pTimer->m_nFixedSnapshotRate;
    m_nSnapshotTime = pTimer->m_nSnapshotTime;
    m_nPreviousSnapshotTime = pTimer->m_nPreviousSnapshotTime;
    m_bPaused = pTimer->m_bPaused;
    m_nPausedCalendarDay = pTimer->m_nPausedCalendarDay;
    m_nPausedTimeOfDay = pTimer->m_nPausedTimeOfDay;
    m_nCalendarDayAdjustment = pTimer->m_nCalendarDayAdjustment;
    m_nTimeOfDayAdjustment = pTimer->m_nTimeOfDayAdjustment;
    m_nMinutesPerHour = pTimer->m_nMinutesPerHour;
    m_nMillisecondsPerDay = pTimer->m_nMillisecondsPerDay;
    m_nSecondsPerDay = pTimer->m_nSecondsPerDay;
}

// PC 0x004A58F0
unsigned long CWorldTimer::AddWorldTimes(unsigned long nCalendarDay1, unsigned long nTimeOfDay1, unsigned long nCalendarDay2, unsigned long nTimeOfDay2, unsigned long* pCalendarDay, unsigned long* pTimeOfDay)
{
    if (nTimeOfDay1 >= m_nMillisecondsPerDay || nTimeOfDay2 >= m_nMillisecondsPerDay)
    {
        return WORLD_TIME_INVALID;
    }
    *pCalendarDay = nCalendarDay2 + nCalendarDay1;
    *pTimeOfDay = nTimeOfDay1 + nTimeOfDay2;
    if (nTimeOfDay1 + nTimeOfDay2 >= m_nMillisecondsPerDay)
    {
        ++*pCalendarDay;
        *pTimeOfDay -= m_nMillisecondsPerDay;
    }
    return 0;
}

// PC 0x004A5B80
unsigned long CWorldTimer::SubtractWorldTimes(unsigned long nCalendarDay1, unsigned long nTimeOfDay1, unsigned long nCalendarDay2, unsigned long nTimeOfDay2, unsigned long* pCalendarDay, unsigned long* pTimeOfDay)
{
    if (CompareWorldTimes(nCalendarDay1, nTimeOfDay1, nCalendarDay2, nTimeOfDay2) == -1)
    {
        *pCalendarDay = 0;
        *pTimeOfDay = 0;
        return WORLD_TIME_INVALID;
    }
    *pCalendarDay = nCalendarDay1 - nCalendarDay2;
    *pTimeOfDay = nTimeOfDay1 - nTimeOfDay2;
    if (nTimeOfDay1 - nTimeOfDay2 >= m_nMillisecondsPerDay)
    {
        --*pCalendarDay;
        *pTimeOfDay += m_nMillisecondsPerDay;
    }
    return 0;
}

// PC 0x004A5940
int CWorldTimer::CompareWorldTimes(unsigned long nCalendarDay1, unsigned long nTimeOfDay1, unsigned long nCalendarDay2, unsigned long nTimeOfDay2)
{
    if (nTimeOfDay1 >= m_nMillisecondsPerDay || nTimeOfDay2 >= m_nMillisecondsPerDay)
    {
        return WORLD_TIME_INVALID;
    }
    if (nCalendarDay1 == nCalendarDay2)
    {
        if (nTimeOfDay1 > nTimeOfDay2)
        {
            return 1;
        }
        if (nTimeOfDay1 < nTimeOfDay2)
        {
            return -1;
        }
        return 0;
    }
    if (nCalendarDay1 > nCalendarDay2)
    {
        return 1;
    }
    return -1;
}

// PC 0x004A5BF0
void CWorldTimer::PauseWorldTimer()
{
    if (!m_bPaused)
    {
        unsigned long nCalendarDay;
        unsigned long nTimeOfDay;
        GetWorldTime(&nCalendarDay, &nTimeOfDay);
        m_nPausedCalendarDay = nCalendarDay;
        m_nPausedTimeOfDay = nTimeOfDay;
        m_bPaused = TRUE;
    }
}

// PC 0x004A5990
void CWorldTimer::UnpauseWorldTimer()
{
    if (m_bPaused == TRUE)
    {
        unsigned __int64 nMilliseconds = m_nSnapshotTime / MICROSECONDS_IN_MILLISECOND;
        m_nCalendarDayAdjustment = m_nPausedCalendarDay - nMilliseconds / m_nMillisecondsPerDay;
        m_nTimeOfDayAdjustment = m_nPausedTimeOfDay - nMilliseconds % m_nMillisecondsPerDay;
        m_nLastTimer = g_pExoBase->GetExoTimers()->GetHighResolutionTimer();
        m_bPaused = FALSE;
    }
}

unsigned long CWorldTimer::GetWorldTimeCalendarDay()
{
    unsigned long nCalendarDay;
    unsigned long nTimeOfDay;
    GetWorldTime(&nCalendarDay, &nTimeOfDay);
    return nCalendarDay;
}

CExoString CWorldTimer::GetWorldTimeCalendarDayString()
{
    CExoString sDate;
    unsigned long nYear;
    unsigned long nMonth;
    unsigned long nDay;
    ConvertFromCalendarDay(GetWorldTimeCalendarDay(), &nYear, &nMonth, &nDay);
    sDate.Format("%02d/%02d/%04d", nDay, nMonth, nYear);
    return sDate;
}

unsigned long CWorldTimer::GetWorldTimeTimeOfDay()
{
    unsigned long nCalendarDay;
    unsigned long nTimeOfDay;
    GetWorldTime(&nCalendarDay, &nTimeOfDay);
    return nTimeOfDay;
}

CExoString CWorldTimer::GetWorldTimeTimeOfDayString()
{
    CExoString sTime;
    unsigned long nHour;
    unsigned long nMinute;
    unsigned long nSecond;
    unsigned long nMillisecond;
    ConvertFromTimeOfDay(GetWorldTimeTimeOfDay(), &nHour, &nMinute, &nSecond, &nMillisecond);
    sTime.Format("%02d:%02d:%02d.%03d", nHour, nMinute, nSecond, nMillisecond);
    return sTime;
}

CExoString CWorldTimer::TranslateWorldTimeToString(unsigned long nCalendarDay, unsigned long nTimeOfDay)
{
    CExoString sResult;
    unsigned long nYear;
    unsigned long nMonth;
    unsigned long nDay;
    unsigned long nHour;
    unsigned long nMinute;
    unsigned long nSecond;
    unsigned long nMillisecond;
    ConvertFromCalendarDay(nCalendarDay, &nYear, &nMonth, &nDay);
    ConvertFromTimeOfDay(nTimeOfDay, &nHour, &nMinute, &nSecond, &nMillisecond);
    sResult.Format("Day %02d of Month %02d, %04d  [%02d:%02d]", nDay, nMonth, nYear, nHour, nMinute);
    return sResult;
}

unsigned long CWorldTimer::GetWorldTimeYear()
{
    unsigned long nYear;
    unsigned long nMonth;
    unsigned long nDay;
    ConvertFromCalendarDay(GetWorldTimeCalendarDay(), &nYear, &nMonth, &nDay);
    return nYear;
}

unsigned long CWorldTimer::GetWorldTimeMonth()
{
    unsigned long nYear;
    unsigned long nMonth;
    unsigned long nDay;
    ConvertFromCalendarDay(GetWorldTimeCalendarDay(), &nYear, &nMonth, &nDay);
    return nMonth;
}

unsigned long CWorldTimer::GetWorldTimeDay()
{
    unsigned long nYear;
    unsigned long nMonth;
    unsigned long nDay;
    ConvertFromCalendarDay(GetWorldTimeCalendarDay(), &nYear, &nMonth, &nDay);
    return nDay;
}

// PC 0x004A5C30
unsigned long CWorldTimer::GetWorldTimeHour()
{
    unsigned long nCalendarDay;
    unsigned long nTimeOfDay;
    GetWorldTime(&nCalendarDay, &nTimeOfDay);
    return nTimeOfDay / MILLISECONDS_IN_SECOND / SECONDS_IN_MINUTE / m_nMinutesPerHour;
}

// PC 0x004A5C90
unsigned long CWorldTimer::GetWorldTimeMinute()
{
    unsigned long nCalendarDay;
    unsigned long nTimeOfDay;
    GetWorldTime(&nCalendarDay, &nTimeOfDay);
    return nTimeOfDay / MILLISECONDS_IN_SECOND / SECONDS_IN_MINUTE % m_nMinutesPerHour;
}

// PC 0x004A5CF0
unsigned long CWorldTimer::GetWorldTimeSecond()
{
    unsigned long nCalendarDay;
    unsigned long nTimeOfDay;
    GetWorldTime(&nCalendarDay, &nTimeOfDay);
    return nTimeOfDay / MILLISECONDS_IN_SECOND % SECONDS_IN_MINUTE;
}

// PC 0x004A5D40
unsigned long CWorldTimer::GetWorldTimeMillisecond()
{
    unsigned long nCalendarDay;
    unsigned long nTimeOfDay;
    GetWorldTime(&nCalendarDay, &nTimeOfDay);
    return nTimeOfDay % MILLISECONDS_IN_SECOND;
}

// PC 0x004A5A00
unsigned long CWorldTimer::GetCalendarDayFromSeconds(float fSeconds)
{
    if (fSeconds < (float)m_nSecondsPerDay)
    {
        return 0;
    }
    unsigned long nCalendarDay = 0;
    float fTime = fSeconds;
    while (fTime >= (float)m_nSecondsPerDay)
    {
        fTime -= (float)m_nSecondsPerDay;
        nCalendarDay++;
    }
    return nCalendarDay;
}

// PC 0x004A5A70
unsigned long CWorldTimer::GetTimeOfDayFromSeconds(float fSeconds)
{
    if (fSeconds < 0.0f)
    {
        return 0;
    }
    float fSecondsPerDay = (float)m_nSecondsPerDay;
    if (fSeconds < fSecondsPerDay)
    {
        return (int)(fSeconds * 1000.0f);
    }
    float fTime = fSeconds;
    while (fTime >= (float)m_nSecondsPerDay)
    {
        fTime -= (float)m_nSecondsPerDay;
    }
    return (int)(fTime * 1000.0f);
}

// PC 0x004A5D90
void CWorldTimer::AdvanceToTime(int nHour, int nMinute, int nSecond, int nMillisecond)
{
    if (nHour < 0 || nMinute < 0 || nSecond < 0 || nMillisecond < 0)
    {
        return;
    }
    nSecond += (unsigned long)nMillisecond / MILLISECONDS_IN_SECOND;
    nMillisecond %= 1000;
    nMinute += (unsigned long)nSecond / SECONDS_IN_MINUTE;
    nSecond %= 60;
    nHour += (unsigned long)nMinute / 60;
    nMinute %= 60;
    unsigned long nDays = (unsigned long)nHour / (MAX_HOUR + 1);
    nHour %= (int)(MAX_HOUR + 1);
    unsigned long nCalendarDay;
    unsigned long nTimeOfDay;
    GetWorldTime(&nCalendarDay, &nTimeOfDay);
    unsigned long nDay = nCalendarDay % DAYS_IN_MONTH;
    unsigned long nMonth = nCalendarDay / DAYS_IN_MONTH % MONTHS_IN_YEAR;
    unsigned long nYear = nCalendarDay / DAYS_IN_MONTH / MONTHS_IN_YEAR;
    if (nDays == 0)
    {
        if (CompareWorldTimes(nCalendarDay, nTimeOfDay, nCalendarDay,
                              ConvertToTimeOfDay(nHour, nMinute, nSecond, nMillisecond)) == 1)
        {
            nDays = 1;
        }
    }
    if (nDays > 0)
    {
        nDay += nDays;
        nMonth += nDay / (MAX_DAY + 1);
        nDay %= MAX_DAY + 1;
        nYear += nMonth / (MAX_MONTH + 1);
        nMonth %= MAX_MONTH + 1;
        if (nYear > MAX_YEAR)
        {
            return;
        }
    }
    SetWorldTime(ConvertToCalendarDay(nYear, nMonth, nDay),
                 ConvertToTimeOfDay(nHour, nMinute, nSecond, nMillisecond), FALSE);
}

// PC 0x004A5F40
BOOL CWorldTimer::IsDay()
{
    unsigned long nHour = GetWorldTimeHour();
    return nHour >= 7 && nHour < 17;
}

// PC 0x004A5F60
BOOL CWorldTimer::IsDawn()
{
    unsigned long nHour = GetWorldTimeHour();
    return nHour >= 6 && nHour < 7;
}

// PC 0x004A5F80
BOOL CWorldTimer::IsDusk()
{
    unsigned long nHour = GetWorldTimeHour();
    return nHour >= 17 && nHour < 18;
}

// PC 0x004A5FA0
BOOL CWorldTimer::IsNight()
{
    unsigned long nHour = GetWorldTimeHour();
    return nHour >= 18 && nHour < 6;
}

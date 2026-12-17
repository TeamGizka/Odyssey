#ifndef WORLDTIMER_H
#define WORLDTIMER_H

#include "ITimer.h"

class MutableGFF;
class MutableGFFStructInstance;

namespace EC
{

class WorldTimer : public ITimer
{
public:
    WorldTimer();

    virtual float GetTimeSinceUpdate();
    virtual double UpdateWorldTimer();
    virtual void SetPaused(bool a_bPaused);
    virtual int LoadDataFromGFF(MutableGFFStructInstance& a_Struct);
    virtual void SaveDataToGFF(MutableGFFStructInstance& a_Struct);

    void SetSnapshotTime();
    __int64 GetSnapshotTime();
    void SetWorldTime(int a_nCalendarDay, int a_nTimeOfDay, bool a_bUpdateSnapshot);
    void GetWorldTime(int* a_pnCalendarDay, unsigned int* a_pnTimeOfDay);
    int AddWorldTimes(int a_nDay1, int a_nTime1, int a_nDay2, int a_nTime2, int* a_pnDay, int* a_pnTime);
    int CompareWorldTimes(int a_nDay1, int a_nTime1, int a_nDay2, int a_nTime2);
    unsigned int ConvertToCalendarDay(unsigned int a_nYear, unsigned int a_nMonth, unsigned int a_nDay) const;
    unsigned int ConvertToTimeOfDay(unsigned int a_nHour, unsigned int a_nMinute, unsigned int a_nSecond, unsigned int a_nMillisecond);
    int GetTimeOfDayFromSeconds(float a_fSeconds);
    int GetCalendarDayFromSeconds(float a_fSeconds);
    void PauseWorldTimer();
    void UnpauseWorldTimer();
    void SetMinutesPerHour(unsigned char a_nMinutesPerHour);
    void SetWorldTime(unsigned int a_nYear, unsigned int a_nMonth, unsigned int a_nDay, unsigned int a_nHour,
                      unsigned int a_nMinute, unsigned int a_nSecond, unsigned int a_nMillisecond, bool a_bUpdateSnapshot);
    int SubtractWorldTimes(int a_nDay1, int a_nTime1, int a_nDay2, int a_nTime2, int* a_pnDay, unsigned int* a_pnTime);

    static unsigned int AddStructDefinition(MutableGFF* a_pGFF);

protected:
    bool    m_bFixedSnapshotRate;
    int     m_nFixedSnapshotRate;
    __int64 m_nSnapshotTime;
    __int64 m_nPreviousSnapshotTime;
    int     m_nPausedCalendarDay;
    int     m_nPausedTimeOfDay;
    int     m_nCalendarDayOffset;
    int     m_nTimeOfDayOffset;
    int     m_nMinutesPerHour;
    int     m_nMillisecondsPerDay;
    int     m_nSecondsPerDay;
    float   m_fSnapshotScale;
    bool    m_bPaused;
};

}

#endif // WORLDTIMER_H

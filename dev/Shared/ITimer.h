#ifndef ITIMER_H
#define ITIMER_H

namespace EC
{

class ITimer
{
public:
    ITimer();
    virtual ~ITimer();

    virtual double Update(float a_fFixedTimeStep);
    virtual float GetElapsedTime();
    virtual int GetElapsedMilliseconds();
    virtual float GetTimeSinceUpdate();
    virtual double GetTotalTime();

protected:
    __int64 m_nLastTime;
    float   m_fElapsedTime;
    double  m_dTotalTime;
};

}

#endif // ITIMER_H

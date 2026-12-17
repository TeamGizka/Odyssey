#include "ITimer.h"
#include "Utilities.h"

namespace EC
{

// PC 0x004CB130
ITimer::ITimer()
{
    m_fElapsedTime = 0.0f;
    m_dTotalTime = 0.0;
    m_nLastTime = Utilities::GetTimeStamp();
}

// PC 0x004CB160
double ITimer::Update(float a_fFixedTimeStep)
{
    __int64 nTime = Utilities::GetTimeStamp();
    if (nTime >= m_nLastTime)
    {
        m_fElapsedTime = (float)((double)(nTime - m_nLastTime) / 1000000.0);
    }
    if (a_fFixedTimeStep > 0.0f)
    {
        m_fElapsedTime = 1.0f / a_fFixedTimeStep;
    }
    m_nLastTime = nTime;
    m_dTotalTime += m_fElapsedTime;
    return m_dTotalTime;
}

// PC 0x004CB1D0
float ITimer::GetTimeSinceUpdate()
{
    return (float)((double)(Utilities::GetTimeStamp() - m_nLastTime) / 1000000.0);
}

// PC 0x004CB220
ITimer::~ITimer()
{
}

// PC 0x004CB230
float ITimer::GetElapsedTime()
{
    return m_fElapsedTime;
}

// PC 0x004CB240
int ITimer::GetElapsedMilliseconds()
{
    return (int)(m_fElapsedTime * 1000.0f);
}

// PC 0x004CB250
double ITimer::GetTotalTime()
{
    return m_dTotalTime;
}

}

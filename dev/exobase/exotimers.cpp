#include "exobase.h"

// PC 0x00653100
CExoTimers::CExoTimers()
{
    LARGE_INTEGER nFrequency;

    m_bHighResolution = QueryPerformanceFrequency(&nFrequency);

    if (m_bHighResolution == TRUE)
    {
        m_nFrequency = nFrequency.QuadPart;
        m_bLowFrequency = FALSE;

        if (m_nFrequency / 1000000 < 200)
        {
            m_bLowFrequency = TRUE;
            m_dMicrosecondsPerTick = (double)nFrequency.QuadPart * 0.000001;
            return;
        }

        m_nFrequencyMHz = nFrequency.QuadPart / 1000000;
    }
}

// PC 0x00653190
unsigned __int64 CExoTimers::GetHighResolutionTimer()
{
    if (m_bHighResolution == TRUE)
    {
        LARGE_INTEGER nCounter;
        QueryPerformanceCounter(&nCounter);

        if (m_bLowFrequency == TRUE)
        {
            return (unsigned __int64)((double)nCounter.QuadPart / m_dMicrosecondsPerTick);
        }

        return nCounter.QuadPart / m_nFrequencyMHz;
    }

    return GetTickCount() * (unsigned __int64)1000;
}

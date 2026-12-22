#include "exobase.h"
#if defined(_WIN32) && !defined(_XBOX)
#include <windows.h>
#else
#include "platform.h"
#endif
// PC 0x00637900 GOG 0x00637800 Xbox 0x0014D230
CExoTimersInternal::CExoTimersInternal()
{
    LARGE_INTEGER nFrequency;
    m_bHighResolution = QueryPerformanceFrequency(&nFrequency);
    if (m_bHighResolution == TRUE)
    {
        m_nFrequency = nFrequency.QuadPart;
        m_bLowFrequency = FALSE;
        if ((unsigned __int64)nFrequency.QuadPart / 1000000 < 200)
        {
            m_bLowFrequency = TRUE;
            m_dMicrosecondsPerTick =
                1.0 / ((double)nFrequency.QuadPart * 0.000001);
        }
        else
        {
            m_dMicrosecondsPerTick =
                1.0 / ((double)nFrequency.QuadPart * 0.000001);
            m_nFrequencyMHz = nFrequency.QuadPart / 1000000;
        }
    }
}
// PC 0x004015A0 GOG 0x004015A0 Xbox 0x001A2B40
CExoTimersInternal::~CExoTimersInternal()
{
}
// PC 0x006379A0 GOG 0x006378A0 Xbox 0x0014D2D0
unsigned long CExoTimersInternal::GetLowResolutionTimer()
{
    return GetTickCount();
}
// PC 0x006379B0 GOG 0x006378B0 Xbox 0x0014D2E0
unsigned __int64 CExoTimersInternal::GetHighResolutionTimer()
{
    if (m_bHighResolution == TRUE)
    {
        LARGE_INTEGER nCounter;
        QueryPerformanceCounter(&nCounter);
        if (m_bLowFrequency == TRUE)
        {
            return (unsigned __int64)((double)nCounter.QuadPart *
                                      m_dMicrosecondsPerTick);
        }
        else
        {
            return (unsigned __int64)((double)nCounter.QuadPart *
                                      m_dMicrosecondsPerTick);
        }
    }
    return (unsigned __int64)GetTickCount() * 1000;
}

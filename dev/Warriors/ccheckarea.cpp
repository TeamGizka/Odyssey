///////////////////////////////////////////////////////////////////////////////
//  ccheckarea.cpp
//
//  The debug commands that check the walk mesh and the frame rate of an area.
///////////////////////////////////////////////////////////////////////////////

#include "ccheckarea.h"
#include "cappbase.h"
#include "worldtimer.h"

#define CHECK_WALK_MESH_DURATION    0.0f
#define CHECK_FRAME_RATE_DURATION   1.0f

BOOL CCheckArea::m_bCheck = FALSE;
BOOL CCheckArea::m_bInitPosition = FALSE;
Vector CCheckArea::m_vCurrentCheckPosition;
float CCheckArea::m_fCurrentFacing = 0.0f;
float CCheckArea::m_nTimerDuration = 0.0f;
float CCheckArea::m_fFacingGranularity = 45.0f;
float CCheckArea::m_fWalkMeshGranularity = 0.1f;
unsigned long CCheckArea::m_nTimerDurationCalendar = 0;
unsigned long CCheckArea::m_nTimerDurationTimeOfDay = 0;

char* CheckWalkMesh(char* szArguments)
{
    CCheckArea::m_nTimerDuration = CHECK_WALK_MESH_DURATION;
    CCheckArea::Init();
    return "Starting walk mesh check";
}

void CCheckArea::Init()
{
    m_bCheck = TRUE;
    m_bInitPosition = TRUE;

    unsigned long nDurationCalendar = g_pAppBase->GetWorldTimer()->GetCalendarDayFromSeconds(m_nTimerDuration);
    unsigned long nDurationTimeOfDay = g_pAppBase->GetWorldTimer()->GetTimeOfDayFromSeconds(m_nTimerDuration);
    unsigned long nCalendarDay;
    unsigned long nTimeOfDay;
    g_pAppBase->GetWorldTimer()->GetWorldTime(&nCalendarDay, &nTimeOfDay);
    g_pAppBase->GetWorldTimer()->AddWorldTimes(nCalendarDay, nTimeOfDay, nDurationCalendar, nDurationTimeOfDay, &m_nTimerDurationCalendar, &m_nTimerDurationTimeOfDay);
}

char* CheckFrameRate(char* szArguments)
{
    CCheckArea::m_nTimerDuration = CHECK_FRAME_RATE_DURATION;
    CCheckArea::m_fCurrentFacing = 0.0f;
    CCheckArea::Init();
    return "Starting frame rate check";
}

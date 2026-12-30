#ifndef _CCHECKAREA_H_
#define _CCHECKAREA_H_

#include "exobase.h"
#include "../Math3D/math3d.h"

//
//
//
//
//
//

class CCheckArea
{
public:
    static void Init();

    static BOOL m_bCheck;
    static BOOL m_bInitPosition;
    static Vector m_vCurrentCheckPosition;
    static float m_fCurrentFacing;
    static float m_nTimerDuration;
    static unsigned long m_nTimerDurationCalendar;
    static unsigned long m_nTimerDurationTimeOfDay;
    static float m_fFacingGranularity;
    static float m_fWalkMeshGranularity;
};

#endif

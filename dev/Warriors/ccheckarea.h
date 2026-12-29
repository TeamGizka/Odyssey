#ifndef _CCHECKAREA_H_
#define _CCHECKAREA_H_

#include "exobase.h"
#include "../Math3D/math3d.h"

///////////////////////////////////////////////////////////////////////////////
//  CCheckArea
//
//  The check of the walk mesh and of the frame rate, position by position,
//  that a debug command starts in the area of the player.
///////////////////////////////////////////////////////////////////////////////

class CCheckArea
{
public:
    static void Init();

    static BOOL m_bCheck;
    static BOOL m_bInitPosition;
    static Vector m_vCurrentCheckPosition;
    static float m_fCurrentFacing;
    static float m_nTimerDuration;                  // seconds at one position
    static unsigned long m_nTimerDurationCalendar;
    static unsigned long m_nTimerDurationTimeOfDay;
    static float m_fFacingGranularity;              // degrees between two views
    static float m_fWalkMeshGranularity;            // metres between two positions
};

#endif

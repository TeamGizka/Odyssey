///////////////////////////////////////////////////////////////////////////////
//  cgamepause.cpp
//
//  The game stays paused while one of these exists.
///////////////////////////////////////////////////////////////////////////////

#include "exobase.h"
#include "../Math3D/math3d.h"
#include "cgamepause.h"
#include "cappbase.h"

int CGamePause::m_nRefCount;

// PC 0x00457D30
CGamePause::CGamePause()
{
    if (m_nRefCount == 0)
    {
        g_pAppBase->SetGamePaused(TRUE, FALSE);
    }
    m_nRefCount++;
}

// PC 0x00457D60
CGamePause::~CGamePause()
{
    m_nRefCount--;
    if (m_nRefCount == 0)
    {
        g_pAppBase->SetGamePaused(FALSE, FALSE);
    }
}

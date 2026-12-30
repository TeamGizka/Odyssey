///////////////////////////////////////////////////////////////////////////////
//  cmgingamestats.cpp
//
//  The health, the chi and the lives of the ship in the mini-game.
///////////////////////////////////////////////////////////////////////////////

#include "exobase.h"
#include "../Math3D/math3d.h"
#include "cmgingamestats.h"

#define MGSTATS_CHANGE_TIME     0.1f
#define MGSTATS_MAX_HEALTH      10
#define MGSTATS_MAX_CHI         100
#define MGSTATS_PULSE_STEP      0.1f
#define MGSTATS_PULSE_TIME      0.25f

// PC 0x00533E30
CPanelMGInGameStats::CPanelMGInGameStats(CManagerWarriors* pManager)
    : CGuiPanel(pManager)
{
    StartLoadFromLayout("lti_fltingcombat");
    InitControl(m_pbHealth, "ProgBarPlayerHealth", TRUE);
    InitControl(m_pbChi, "ProgBarPlayerChi", TRUE);
    InitControl(m_albShip[0], "LabelShip0", TRUE);
    InitControl(m_albShip[1], "LabelShip1", TRUE);
    m_pbHealth.m_cFill.m_cParams.m_bRoundTilesX = FALSE;
    m_pbChi.m_cFill.m_cParams.m_bRoundTilesX = FALSE;
    m_pbHealth.SetMaxValue(MGSTATS_MAX_HEALTH);
    m_pbChi.SetMaxValue(MGSTATS_MAX_CHI);
    m_pbHealth.SetCurValue(0, 0.0f);
    m_pbChi.SetCurValue(0, 0.0f);
    StopLoadFromLayout();
}

// PC 0x00533D10
void CPanelMGInGameStats::UpdateStats(int nChi, int nHealth)
{
    m_pbChi.SetCurValue(nChi, MGSTATS_CHANGE_TIME);
    m_pbHealth.SetCurValue(nHealth, MGSTATS_CHANGE_TIME);
}

// PC 0x00533D50
void CPanelMGInGameStats::SetLives(int nLives)
{
    if (nLives == 2)
    {
        m_albShip[0].m_bVisible = TRUE;
        m_albShip[1].m_bVisible = TRUE;
    }
    else if (nLives == 1)
    {
        m_albShip[0].m_bVisible = TRUE;
        m_albShip[1].m_bVisible = FALSE;
    }
    else
    {
        m_albShip[0].m_bVisible = FALSE;
        m_albShip[1].m_bVisible = FALSE;
    }
}

// PC 0x00533DA0
void CPanelMGInGameStats::SetChiIsPulsing(BOOL bPulsing)
{
    if (bPulsing)
    {
        m_pbChi.m_cBorder.m_cEventScheduler.AddEventFade(1.0f, 0.0f, MGSTATS_PULSE_STEP, MGSTATS_PULSE_TIME, 0.0f, GUI_EVENT_TYPE_APPEND);
        m_pbChi.m_cBorder.m_cEventScheduler.AddEventFade(0.0f, 1.0f, MGSTATS_PULSE_STEP, MGSTATS_PULSE_TIME, 0.25f, GUI_EVENT_TYPE_APPEND);
        m_pbChi.m_cBorder.m_cEventScheduler.AddEventFade(1.0f, 0.0f, MGSTATS_PULSE_STEP, MGSTATS_PULSE_TIME, 0.5f, GUI_EVENT_TYPE_APPEND);
        m_pbChi.m_cBorder.m_cEventScheduler.AddEventFade(0.0f, 1.0f, MGSTATS_PULSE_STEP, MGSTATS_PULSE_TIME, 0.75f, GUI_EVENT_TYPE_APPEND);
    }
}

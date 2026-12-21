#ifndef _CMGINGAMESTATS_H_
#define _CMGINGAMESTATS_H_

#include "cgui.h"
#include "cguimanager.h"

#define MGSTATS_MAX_SHIPS       2

///////////////////////////////////////////////////////////////////////////////
//  CPanelMGInGameStats
//
//  The health, the chi and the lives of the ship in the mini-game.
///////////////////////////////////////////////////////////////////////////////

class CPanelMGInGameStats : public CGuiPanel
{
public:
    CPanelMGInGameStats(CManagerWarriors* pManager);
    virtual ~CPanelMGInGameStats() {}

    void UpdateStats(int nChi, int nHealth);
    void SetLives(int nLives);
    void SetChiIsPulsing(int bPulsing);

    CGuiLabel m_albShip[MGSTATS_MAX_SHIPS]; // +212, the ships left
    CGuiProgressBar m_pbHealth;             // +1204
    CGuiProgressBar m_pbChi;                // +1760 (2316 bytes)
};

// PC 0x00681910
inline void CManagerWarriors::ShowMGInGameStats()
{
    m_pPanel132 = new CPanelMGInGameStats(this);
    AddPanel(m_pPanel132, FALSE, TRUE);
}

#endif

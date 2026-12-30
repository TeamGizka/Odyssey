#ifndef _CMGINGAMESTATS_H_
#define _CMGINGAMESTATS_H_

#include "cguicontrol.h"
#include "cguimanager.h"

#define MGSTATS_MAX_SHIPS       2

//
//
//
//
//

class CPanelMGInGameStats : public CGuiPanel
{
public:
    CPanelMGInGameStats(CManagerWarriors* pManager);

    void UpdateStats(int nChi, int nHealth);
    void SetLives(int nLives);
    void SetChiIsPulsing(BOOL bPulsing);

    CGuiLabel m_albShip[MGSTATS_MAX_SHIPS]; // +212
    CGuiProgressBar m_pbHealth;             // +1204
    CGuiProgressBar m_pbChi;                // +1760
};

// PC 0x00681910
inline void CManagerWarriors::ShowMGInGameStats()
{
    m_pMGInGameStats = new CPanelMGInGameStats(this);
    AddPanel(m_pMGInGameStats, 0, TRUE);
}

#endif

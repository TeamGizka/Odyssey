#ifndef _CMGINGAMESTATS_H_
#define _CMGINGAMESTATS_H_

#include "cgui.h"
#include "cguimanager.h"

///////////////////////////////////////////////////////////////////////////////
//  CPanelMGInGameStats
//
//  The health, the chi and the lives of the ship in the mini-game: the
//  declaration the ship needs.
///////////////////////////////////////////////////////////////////////////////

class CPanelMGInGameStats : public CGuiPanel
{
public:
    CPanelMGInGameStats(CManagerWarriors* pManager);
    virtual ~CPanelMGInGameStats();

    void UpdateStats(int nChi, int nHealth);
    void SetLives(int nLives);
    void SetChiIsPulsing(int bPulsing);

    unsigned char m_pReserved212[2104];     // +212, not named yet (2316 bytes)
};

// PC 0x00681910
inline void CManagerWarriors::ShowMGInGameStats()
{
    m_pPanel132 = new CPanelMGInGameStats(this);
    AddPanel(m_pPanel132, FALSE, TRUE);
}

#endif

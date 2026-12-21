#ifndef _CMGINGAMESTATS_H_
#define _CMGINGAMESTATS_H_

#include "cgui.h"

///////////////////////////////////////////////////////////////////////////////
//  CPanelMGInGameStats
//
//  The health, the chi and the lives of the ship in the mini-game: the
//  declaration the ship needs.
///////////////////////////////////////////////////////////////////////////////

class CPanelMGInGameStats : public CGuiPanel
{
public:
    void UpdateStats(int nChi, int nHealth);
    void SetLives(int nLives);
    void SetChiIsPulsing(int bPulsing);
};

#endif

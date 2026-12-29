#ifndef _MGDEATH_H_
#define _MGDEATH_H_

#include "cguicontrol.h"
#include "cgamepause.h"

///////////////////////////////////////////////////////////////////////////////
//  CPanelMGDeath
//
//  The choice after a lost mini game: again, or back to the area.
///////////////////////////////////////////////////////////////////////////////

class CPanelMGDeath : public CGuiPanel
{
public:
    CPanelMGDeath(CManagerWarriors* pManager);

    void OnRetry(CGuiControl* pControl, long nParam);
    void OnReturn(CGuiControl* pControl, long nParam);

    CGuiLabel m_lblDeath;                   // +212
    CGuiButton m_btnRetry;                  // +708
    CGuiButton m_btnReturn;                 // +1416
    CGamePause m_cPause;                    // +2124
};

#endif

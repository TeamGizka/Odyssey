#ifndef _CMGMULTIPLAYER_H_
#define _CMGMULTIPLAYER_H_

///////////////////////////////////////////////////////////////////////////////
//  cmgmultiplayer.h
//
//  The page that starts the mini-game without a campaign.
///////////////////////////////////////////////////////////////////////////////

#include "cgui.h"
#include "cguicontrol.h"

class CManagerWarriors;

///////////////////////////////////////////////////////////////////////////////
//  CPanelMGMultiplayer
///////////////////////////////////////////////////////////////////////////////
class CPanelMGMultiplayer : public CGuiPanel
{
public:
    CPanelMGMultiplayer(CManagerWarriors* pManager, int nReserved);

    void OnStartButton(CGuiControl* pControl, long nParam);

    CGuiLabel m_lblTitle;
    int m_nReserved;                        // not named yet, only stored
};

#endif

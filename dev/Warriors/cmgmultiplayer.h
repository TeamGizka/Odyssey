#ifndef _CMGMULTIPLAYER_H_
#define _CMGMULTIPLAYER_H_

//
//
//
//
//

#include "cgui.h"
#include "cguicontrol.h"

class CManagerWarriors;

//
//
//
class CPanelMGMultiplayer : public CGuiPanel
{
public:
    CPanelMGMultiplayer(CManagerWarriors* pManager, int nNumPlayers);

    void OnStartButton(CGuiControl* pControl, long nParam);

    CGuiLabel m_lblTitle;
    int m_nNumPlayers;
};

#endif

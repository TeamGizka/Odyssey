#ifndef _CPANELE3QUITGAME_H_
#define _CPANELE3QUITGAME_H_

///////////////////////////////////////////////////////////////////////////////
//  cpanele3quitgame.h
//
//  The question before the demo is left.
///////////////////////////////////////////////////////////////////////////////

#include "cgui.h"
#include "cguicontrol.h"

class CManagerWarriors;

class CPanelE3QuitGame : public CGuiPanel
{
public:
    CPanelE3QuitGame(CManagerWarriors* pManager);

    void OnPress(CGuiControl* pControl, long nParam);

    CGuiLabel m_lblAsk;                     // +212
    CGuiLabel m_lblYes;                     // +708
    CGuiLabel m_lblYesIcon;                 // +1204
    CGuiLabel m_lblNo;                      // +1700
    CGuiLabel m_lblNoIcon;                  // +2196
};

#endif

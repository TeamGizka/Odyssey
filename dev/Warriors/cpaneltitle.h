#ifndef _CPANELTITLE_H_
#define _CPANELTITLE_H_

///////////////////////////////////////////////////////////////////////////////
//  cpaneltitle.h
//
//  The title screen before the menu: the logo and the legend. The game goes to
//  CPanelMenu (cpanelmenu.h) at once.
///////////////////////////////////////////////////////////////////////////////

#include "cgui.h"
#include "cguicontrol.h"

class CManagerWarriors;

///////////////////////////////////////////////////////////////////////////////
//  CPanelTitle
///////////////////////////////////////////////////////////////////////////////
class CPanelTitle : public CGuiPanel
{
public:
    CPanelTitle(CManagerWarriors* pManager);
    virtual void Draw(float fElapsed);

    void OnStartButton(CGuiControl* pControl, long nParam);
    void OnAttractButton(CGuiControl* pControl, long nParam);
    void MoveLogoTo(int nBottom, float fDuration);

    CGuiLabel m_lblLegend;
    CGuiLabel m_lblTitle;
    int m_nLogoBottom;                      // where the logo stands without the menu
};

#endif

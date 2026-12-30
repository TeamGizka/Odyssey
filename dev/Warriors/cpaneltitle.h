#ifndef _CPANELTITLE_H_
#define _CPANELTITLE_H_

//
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
    int m_nLogoBottom;
};

#endif

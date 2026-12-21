#ifndef _CPANELTUTORIAL_H_
#define _CPANELTUTORIAL_H_

#include "cgui.h"
#include "cguicontrol.h"
#include "cgamepause.h"

///////////////////////////////////////////////////////////////////////////////
//  cpaneltutorial.h
//
//  The panel that shows the image of a tutorial.
///////////////////////////////////////////////////////////////////////////////

class CPanelTutorial : public CGuiPanel
{
public:
    CPanelTutorial(CManagerWarriors* pManager);
    virtual void Draw(float fElapsed);

    void OnOk(CGuiControl* pControl, long nParam);
    void SetImage(CExoString sImage);

    CGuiLabel m_lblReserved212;             // +212, not in the layout
    CGuiLabel m_lblReserved708;             // +708, not in the layout
    CGuiLabel m_lblContinue;                // +1204
    CGuiLabel m_lblImage;                   // +1700
    CGamePause m_cGamePause;                // +2196
};

#endif

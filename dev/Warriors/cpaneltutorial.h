#ifndef _CPANELTUTORIAL_H_
#define _CPANELTUTORIAL_H_

#include "cgui.h"
#include "cguicontrol.h"
#include "cgamepause.h"

//
//
//
//
//

class CPanelTutorial : public CGuiPanel
{
public:
    CPanelTutorial(CManagerWarriors* pManager);
    virtual void Draw(float fElapsed);

    void OnOk(CGuiControl* pControl, long nParam);
    void SetImage(CExoString sImage);

    CGuiLabel m_lblTitle;                   // +212
    CGuiLabel m_lblText;                    // +708
    CGuiLabel m_lblContinue;                // +1204
    CGuiLabel m_lblImage;                   // +1700
    CGamePause m_cGamePause;                // +2196
};

#endif

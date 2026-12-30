#ifndef _CPANELHINT_H_
#define _CPANELHINT_H_

//
//
//
//
//

#include "cgui.h"
#include "cguicontrol.h"

class CManagerWarriors;

class CPanelHint : public CGuiPanel
{
public:
    CPanelHint(CManagerWarriors* pManager);

    void SetHintText(STRREF nStrRef);
    void Fade(BOOL bFadeIn, float fDelay);

    CGuiLabel m_lblBack;                    // +212
    CGuiLabel m_lblIcon;                    // +708
    CGuiLabel m_lblHint;                    // +1204
    CGuiLabel m_lblText;                    // +1700
};

#endif

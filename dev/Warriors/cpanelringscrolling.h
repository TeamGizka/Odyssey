#ifndef _CPANELRINGSCROLLING_H_
#define _CPANELRINGSCROLLING_H_

//
//
//
//
//

#include "cgui.h"
#include "cguicontrol.h"

class CManagerWarriors;

class CPanelRingScrolling : public CGuiPanel
{
public:
    CPanelRingScrolling(CManagerWarriors* pManager);
    void Run(float fFadeTime, float fScrollTime);
    void SetImages(CExoString& sLeft, CExoString& sRight);

    BOOL m_bScrolling;                      // +212
    CGuiLabel m_lblLeft;                    // +216
    CGuiLabel m_lblRight;                   // +712
};

#endif

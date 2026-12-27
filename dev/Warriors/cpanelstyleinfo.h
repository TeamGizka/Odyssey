#ifndef _CPANELSTYLEINFO_H_
#define _CPANELSTYLEINFO_H_

#include "cgui.h"
#include "cguicontrol.h"

class CManagerWarriors;

///////////////////////////////////////////////////////////////////////////////
//  cpanelstyleinfo.h
//
//  The page that describes one style.
///////////////////////////////////////////////////////////////////////////////

class CPanelStyleInfo : public CGuiPanel
{
public:
    CPanelStyleInfo(CManagerWarriors* pManager);

    void OnB(CGuiControl* pControl, long nParam);
    void OnRStick(CGuiControl* pControl, long nParam);
    void SetStyle(int nStyle);

    CGuiLabel m_lblName;                    // +212
    CGuiListBox m_lbDesc;                   // +708
    CGuiLabel m_lblStyleName;               // +2064, the same control of the layout again
    CGuiLabel m_lblPower;                   // +2560
    CGuiLabel m_lblSpeed;                   // +3056
    CGuiLabel m_lblDamage;                  // +3552
    CGuiLabel m_lblMagic;                   // +4048
    CGuiLabel m_lblButtonB;                 // +4544
    CGuiLabel m_lblButtonBText;             // +5040
    int m_nReserved5536;                    // +5536, not named yet
    int m_nReserved5540;                    // +5540, not named yet
};

#endif

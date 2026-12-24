#ifndef _CPANELFOCUSSTATS_H_
#define _CPANELFOCUSSTATS_H_

#include "cgui.h"
#include "cguicontrol.h"
#include "cgamepause.h"

class C2DA;
class CManagerWarriors;

///////////////////////////////////////////////////////////////////////////////
//  CPanelFocusStats
//
//  The effects of the focus of the player (5280 bytes).
///////////////////////////////////////////////////////////////////////////////

class CPanelFocusStats : public CGuiPanel
{
public:
    CPanelFocusStats(CManagerWarriors* pManager);
    virtual ~CPanelFocusStats();
    virtual void Update(float fElapsed);

    void OnB(CGuiControl* pControl, long nParam);
    void OnStatButton(CGuiControl* pControl, long nParam);
    void InitBar();
    void InitStats();

    CGamePause m_cGamePause;                // +212
    CGuiLabel m_lblTitle;                   // +216
    CGuiProgressBar m_pbFocus;              // +712
    CGuiLabel m_lblCurFocus;                // +1268
    CExoArrayList<CGuiButton> m_lButtons;   // +1764
    CExoArrayList<CGuiLabel> m_lValues;     // +1776
    CGuiLabel m_lblStatTitle;               // +1788
    CGuiLabel m_lblB;                       // +2284
    CGuiLabel m_lblBText;                   // +2780
    CGuiLabel m_lblA;                       // +3276
    CGuiLabel m_lblAText;                   // +3772
    CGuiLabel m_lblDPad;                    // +4268
    CGuiLabel m_lblDPadText;                // +4764
    C2DA* m_p2DA;                           // +5260
    BOOL m_bPlaceCurFocus;                   // +5264, the label follows the bar when it is filled
    Vector m_vDefaultColor;                 // +5268
};

#endif

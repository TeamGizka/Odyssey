#ifndef _CPANELCONVERSATIONSTATS_H_
#define _CPANELCONVERSATIONSTATS_H_

///////////////////////////////////////////////////////////////////////////////
//  cpanelconversationstats.h
//
//  The three conversation skills of the player and the attributes they come from.
///////////////////////////////////////////////////////////////////////////////

#include "cgui.h"
#include "cguicontrol.h"
#include "cgamepause.h"

class CManagerWarriors;

class CPanelConversationStats : public CGuiPanel
{
public:
    CPanelConversationStats(CManagerWarriors* pManager);

    void OnB(CGuiControl* pControl, long nParam);
    void InitStats();

    CGamePause m_cGamePause;                // +212
    CGuiLabel m_lblTitle;                   // +216
    CGuiLabel m_lblBackground;              // +712
    CGuiLabel m_lblIntimidate;              // +1208
    CGuiLabel m_lblNumIntim;                // +1704
    CGuiLabel m_lblIntimi1;                 // +2200
    CGuiLabel m_lblIntimi1Score;            // +2696
    CGuiLabel m_lblIntimi2;                 // +3192
    CGuiLabel m_lblIntimi2Score;            // +3688
    CGuiLabel m_lblIntuition;               // +4184
    CGuiLabel m_lblNumIntui;                // +4680
    CGuiLabel m_lblIntui1;                  // +5176
    CGuiLabel m_lblIntui1Score;             // +5672
    CGuiLabel m_lblIntui2;                  // +6168
    CGuiLabel m_lblIntui2Score;             // +6664
    CGuiLabel m_lblCharm;                   // +7160
    CGuiLabel m_lblNumCharm;                // +7656
    CGuiLabel m_lblCharm1;                  // +8152
    CGuiLabel m_lblCharm1Score;             // +8648
    CGuiLabel m_lblCharm2;                  // +9144
    CGuiLabel m_lblCharm2Score;             // +9640
    CGuiButton m_btnClose;                  // +10136
};

#endif

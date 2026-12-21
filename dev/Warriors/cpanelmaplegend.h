///////////////////////////////////////////////////////////////////////////////
//  cpanelmaplegend.h
//
//  The signs of the area map and what they stand for.
///////////////////////////////////////////////////////////////////////////////

#ifndef _CPANELMAPLEGEND_H_
#define _CPANELMAPLEGEND_H_

#include "cgui.h"
#include "cguicontrol.h"

#define NUM_MAP_LEGEND_ITEMS        7

class CPanelMapLegend : public CGuiPanel
{
public:
    CPanelMapLegend(CManagerWarriors* pManager);

    void OnBackButton(CGuiControl* pControl, long nParam);

    CGuiLabel m_lblTitle;                   // +212
    CGuiLabel m_lblIcons[NUM_MAP_LEGEND_ITEMS]; // +708
    CGuiLabel m_lblNames[NUM_MAP_LEGEND_ITEMS]; // +4180
    CGuiButton m_btnBack;                   // +7652
};

#endif

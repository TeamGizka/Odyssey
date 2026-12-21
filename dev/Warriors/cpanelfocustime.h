#ifndef _CPANELFOCUSTIME_H_
#define _CPANELFOCUSTIME_H_

///////////////////////////////////////////////////////////////////////////////
//  cpanelfocustime.h
//
//  How much of the focus time is left.
///////////////////////////////////////////////////////////////////////////////

#include "cgui.h"
#include "cguicontrol.h"

class CManagerWarriors;

class CPanelFocusTime : public CGuiPanel
{
public:
    CPanelFocusTime(CManagerWarriors* pManager);

    CGuiProgressBar m_pbMain;               // +212
    CGuiLabel m_lblFocusHelp;               // +768
};

#endif

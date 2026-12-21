///////////////////////////////////////////////////////////////////////////////
//  cpanelfocustime.cpp
//
//  How much of the focus time is left.
///////////////////////////////////////////////////////////////////////////////

#include "exobase.h"
#include "cguimanager.h"
#include "cpanelfocustime.h"

// PC 0x00552130
CPanelFocusTime::CPanelFocusTime(CManagerWarriors* pManager)
    : CGuiPanel(pManager)
{
    StartLoadFromLayout("focustime");
    InitControl(m_pbMain, "ProgBarMain", TRUE);
    InitControl(m_lblFocusHelp, "FocusHelp", TRUE);
    StopLoadFromLayout();
}

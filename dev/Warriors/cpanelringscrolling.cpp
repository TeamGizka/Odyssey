///////////////////////////////////////////////////////////////////////////////
//  cpanelringscrolling.cpp
//
//  The two images that scroll past each other around the screen.
///////////////////////////////////////////////////////////////////////////////

#include "exobase.h"
#include "cguimanager.h"
#include "cpanelringscrolling.h"

// PC 0x00580E60
CPanelRingScrolling::CPanelRingScrolling(CManagerWarriors* pManager)
    : CGuiPanel(pManager), m_bScrolling(TRUE)
{
    StartLoadFromLayout("ringscrolling");
    InitControl(m_lblLeft, "LabelLeft", TRUE);
    InitControl(m_lblRight, "LabelRight", TRUE);
    StopLoadFromLayout();
}

///////////////////////////////////////////////////////////////////////////////
//  cpanelhenchmanmode.cpp
//
//  The list of the ways the henchman can fight.
///////////////////////////////////////////////////////////////////////////////

#include "exobase.h"
#include "cguimanager.h"
#include "cpanelhenchmanmode.h"

// PC 0x00552400
void CPanelHenchmanMode::OnCancel(CGuiControl* pControl, long nParam)
{
    m_pManager->AsWarriorsManager()->DeletePanel(PANEL_HENCHMAN_MODE);
}

// PC 0x00552420
CPanelHenchmanMode::CPanelHenchmanMode(CManagerWarriors* pManager)
    : CGuiPanel(pManager)
{
    StartLoadFromLayout("henchmode");
    InitControl(m_lbModes, "lbModes", TRUE);
    InitControl(m_lblOk, "lOk", TRUE);
    InitControl(m_lblOkText, "lOkText", TRUE);
    InitControl(m_lblCancel, "lCancel", TRUE);
    InitControl(m_lblCancelText, "lCancelText", TRUE);
    InitControl(m_lblTitle, "lTitle", TRUE);
    AddEvent(GUIEVENT_ACTIVATE, this, (PFNGUIEVENT)&CPanelHenchmanMode::OnCancel);
    AddEvent(GUIEVENT_BACK, this, (PFNGUIEVENT)&CPanelHenchmanMode::OnCancel);
    AddEvent(GUIEVENT_MOUSE_DOWN, this, (PFNGUIEVENT)&CPanelHenchmanMode::OnCancel);
    AddEvent(GUIEVENT_MOUSE_MIDDLE_DOWN, this, (PFNGUIEVENT)&CPanelHenchmanMode::OnCancel);
    StopLoadFromLayout();
    SetActiveControl(&m_lbModes, FALSE);
}

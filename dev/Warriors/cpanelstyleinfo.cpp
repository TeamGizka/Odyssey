///////////////////////////////////////////////////////////////////////////////
//  cpanelstyleinfo.cpp
//
//  The page that describes one style.
///////////////////////////////////////////////////////////////////////////////

#include "exobase.h"
#include "cpanelstyleinfo.h"
#include "cguimanager.h"

// PC 0x00586BF0
CPanelStyleInfo::CPanelStyleInfo(CManagerWarriors* pManager)
    : CGuiPanel(pManager)
{
    StartLoadFromLayout("styleinfo");
    InitControl(m_lblName, "lStyleName", TRUE);
    InitControl(m_lblStyleName, "lStyleName", TRUE);
    InitControl(m_lbDesc, "LBDesc", TRUE);
    InitControl(m_lblPower, "LabelPower", TRUE);
    InitControl(m_lblSpeed, "LabelSpeed", TRUE);
    InitControl(m_lblDamage, "LabelDamage", TRUE);
    InitControl(m_lblMagic, "LabelMagic", TRUE);
    InitControl(m_lblButtonB, "LabelButtonB", TRUE);
    InitControl(m_lblButtonBText, "LabelButtonBText", TRUE);
    AddEvent(GUIEVENT_BACK, this, (PFNGUIEVENT)&CPanelStyleInfo::OnB);
    AddEvent(GUIEVENT_RSTICK_DOWN, this, (PFNGUIEVENT)&CPanelStyleInfo::OnRStick);
    AddEvent(GUIEVENT_RSTICK_UP, this, (PFNGUIEVENT)&CPanelStyleInfo::OnRStick);
    StopLoadFromLayout();
    CGuiPanel::SetActiveControl(&m_lblButtonB, FALSE);
}

// PC 0x00586B50
void CPanelStyleInfo::OnB(CGuiControl* pControl, long nParam)
{
    m_pManager->AsWarriorsManager()->HideStyleInfoPanel();
    m_pManager->AsWarriorsManager()->DeletePanel(PANEL_STYLE_INFO);
}

// PC 0x00586B90
void CPanelStyleInfo::OnRStick(CGuiControl* pControl, long nParam)
{
    if (nParam == 1 || nParam == 3)
    {
        m_lbDesc.HandleInputEvent(GUIEVENT_UP, 1);
    }
    else if (nParam == -1 || nParam == -3)
    {
        m_lbDesc.HandleInputEvent(GUIEVENT_DOWN, 1);
    }
}

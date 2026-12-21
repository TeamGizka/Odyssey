///////////////////////////////////////////////////////////////////////////////
//  cpanelhelpbar.cpp
//
//  The help text along the bottom of the screen.
///////////////////////////////////////////////////////////////////////////////

#include "exobase.h"
#include "cguimanager.h"
#include "cpanelhelpbar.h"

// PC 0x005522B0
CPanelHelpBar::CPanelHelpBar(CManagerWarriors* pManager)
    : CGuiPanel(pManager)
{
    StartLoadFromLayout("lti_help_bar");
    InitControl(m_lblHelp, "LabelHelp", TRUE);
    StopLoadFromLayout();
}

// PC 0x00552360
CPanelHelpBar::~CPanelHelpBar()
{
}

// PC 0x005523C0
void CPanelHelpBar::SetHelpText(const CExoString& sText)
{
    m_lblHelp.m_cText.m_cParams.SetText(sText);
}

// PC 0x005523D0
void CPanelHelpBar::SetHelpText(unsigned int nStrRef)
{
    m_lblHelp.m_cText.m_cParams.SetStrRef(nStrRef);
}

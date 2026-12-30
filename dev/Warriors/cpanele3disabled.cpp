///////////////////////////////////////////////////////////////////////////////
//  cpanele3disabled.cpp
//
//  The notice over a page the demo builds do not allow.
///////////////////////////////////////////////////////////////////////////////

#include "exobase.h"
#include "cguimanager.h"
#include "cpanele3disabled.h"
#define STRREF_DISABLED             114868
#define STRREF_DISABLED_IN_DEMO     117002

// The number of the demo the build was made for.
extern int E3;

// PC 0x0054F4E0
CPanelE3Disabled::CPanelE3Disabled(CManagerWarriors* pManager)
    : CGuiPanel(pManager)
{
    StartLoadFromLayout("disablering");
    InitControl(m_lblText, "LabelText", TRUE);
    InitControl(m_lblDescription, "LabelDescription", TRUE);
    StopLoadFromLayout();
    unsigned int nStrRef;
    if (E3)
    {
        nStrRef = STRREF_DISABLED_IN_DEMO;
    }
    else
    {
        nStrRef = STRREF_DISABLED;
    }
    m_lblText.m_cText.m_cParams.SetStrRef(nStrRef);
}

// PC 0x0054F600
void CPanelE3Disabled::SetDescription(unsigned long nStrRef, BOOL bShow)
{
    if (nStrRef == STRREF_INVALID)
    {
        m_lblDescription.m_cText.m_cParams.SetText("");
    }
    else
    {
        m_lblDescription.m_cText.m_cParams.SetStrRef(nStrRef);
    }
    m_lblText.m_bVisible = bShow;
}

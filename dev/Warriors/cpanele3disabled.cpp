///////////////////////////////////////////////////////////////////////////////
//  cpanele3disabled.cpp
//
//  The notice over a page the demo builds do not allow.
///////////////////////////////////////////////////////////////////////////////

#include "exobase.h"
#include "cguimanager.h"
#include "cpanele3disabled.h"

// The number of the demo the build was made for.
extern int g_nE3Num;

// PC 0x0054F4E0
CPanelE3Disabled::CPanelE3Disabled(CManagerWarriors* pManager)
    : CGuiPanel(pManager)
{
    StartLoadFromLayout("disablering");
    InitControl(m_lblText, "LabelText", TRUE);
    InitControl(m_lblDescription, "LabelDescription", TRUE);
    StopLoadFromLayout();
    m_lblText.m_cText.m_cParams.SetStrRef(g_nE3Num ? 0x1C90A : 0x1C0B4);
}

// PC 0x0054F600
void CPanelE3Disabled::SetDescription(unsigned int nStrRef, int bShow)
{
    if (nStrRef == -1)
    {
        m_lblDescription.m_cText.m_cParams.SetText("");
    }
    else
    {
        m_lblDescription.m_cText.m_cParams.SetStrRef(nStrRef);
    }
    m_lblText.m_bEnabled = bShow;
}

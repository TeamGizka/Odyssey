#ifndef _CPANELE3DISABLED_H_
#define _CPANELE3DISABLED_H_

///////////////////////////////////////////////////////////////////////////////
//  cpanele3disabled.h
//
//  The notice over a page the demo builds do not allow.
///////////////////////////////////////////////////////////////////////////////

#include "cgui.h"
#include "cguicontrol.h"

class CManagerWarriors;

class CPanelE3Disabled : public CGuiPanel
{
public:
    CPanelE3Disabled(CManagerWarriors* pManager);

    void SetDescription(unsigned long nStrRef, BOOL bShow);

    CGuiLabel m_lblText;                    // +212
    CGuiLabel m_lblDescription;             // +708
};

#endif

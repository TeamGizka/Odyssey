#ifndef _CPANELHELPBAR_H_
#define _CPANELHELPBAR_H_

///////////////////////////////////////////////////////////////////////////////
//  cpanelhelpbar.h
//
//  The help text along the bottom of the screen.
///////////////////////////////////////////////////////////////////////////////

#include "cgui.h"
#include "cguicontrol.h"

class CManagerWarriors;

class CPanelHelpBar : public CGuiPanel
{
public:
    CPanelHelpBar(CManagerWarriors* pManager);
    virtual ~CPanelHelpBar();

    void SetHelpText(const CExoString& sText);
    void SetHelpText(unsigned int nStrRef);

    CGuiLabel m_lblHelp;                    // +212
};

#endif

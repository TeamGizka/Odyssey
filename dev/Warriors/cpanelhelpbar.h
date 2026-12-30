#ifndef _CPANELHELPBAR_H_
#define _CPANELHELPBAR_H_

//
//
//
//
//

#include "cgui.h"
#include "cguicontrol.h"

class CManagerWarriors;

class CPanelHelpBar : public CGuiPanel
{
public:
    CPanelHelpBar(CManagerWarriors* pManager);
    virtual ~CPanelHelpBar();

    void SetHelpText(const CExoString& sText);
    void SetHelpText(STRREF nStrRef);

    CGuiLabel m_lblHelp;                    // +212
};

#endif

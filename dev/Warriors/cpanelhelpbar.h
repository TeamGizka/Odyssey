#ifndef _CPANELHELPBAR_H_
#define _CPANELHELPBAR_H_

#include "cgui.h"

class CManagerWarriors;

///////////////////////////////////////////////////////////////////////////////
//  CPanelHelpBar
//
//  The help text along the bottom of the screen: the declaration the
//  manager needs.
///////////////////////////////////////////////////////////////////////////////
class CPanelHelpBar : public CGuiPanel
{
public:
    CPanelHelpBar(CManagerWarriors* pManager);

    void SetHelpText(const CExoString& sText);
    void SetHelpText(unsigned int nStrRef);
};

#endif

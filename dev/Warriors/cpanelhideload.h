#ifndef _CPANELHIDELOAD_H_
#define _CPANELHIDELOAD_H_

#include "cgui.h"

///////////////////////////////////////////////////////////////////////////////
//  CPanelHideLoad
//
//  The panel that hides the screen while a load runs: the declaration the
//  other panels need.
///////////////////////////////////////////////////////////////////////////////

class CPanelHideLoad : public CGuiPanel
{
public:
    void Run(float fDelay, int bFadeIn);
};

#endif

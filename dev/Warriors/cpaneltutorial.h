#ifndef _CPANELTUTORIAL_H_
#define _CPANELTUTORIAL_H_

#include "cgui.h"

///////////////////////////////////////////////////////////////////////////////
//  CPanelTutorial
//
//  The panel that shows the image of a tutorial.
///////////////////////////////////////////////////////////////////////////////

class CPanelTutorial : public CGuiPanel
{
public:
    void SetImage(CExoString sImage);
};

#endif

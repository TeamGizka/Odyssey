#ifndef _CPANELE3DISABLED_H_
#define _CPANELE3DISABLED_H_

#include "cgui.h"

///////////////////////////////////////////////////////////////////////////////
//  CPanelE3Disabled
//
//  The notice over a page the demo builds do not allow: the declaration the
//  in-game ring needs.
///////////////////////////////////////////////////////////////////////////////

class CPanelE3Disabled : public CGuiPanel
{
public:
    void SetDescription(unsigned int nStrRef, int bShow);
};

#endif

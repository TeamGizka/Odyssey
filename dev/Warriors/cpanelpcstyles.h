#ifndef _CPANELPCSTYLES_H_
#define _CPANELPCSTYLES_H_

#include "cgui.h"

class CManagerWarriors;

///////////////////////////////////////////////////////////////////////////////
//  CPanelStyle
//
//  The page of the player's styles: the declaration the level up needs.
///////////////////////////////////////////////////////////////////////////////

class CPanelStyle : public CGuiPanel
{
public:
    CPanelStyle(CManagerWarriors* pManager, int bInGame);

    void LoadPage();
};

#endif

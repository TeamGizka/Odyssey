#ifndef _CPANELSTYLEFLASH_H_
#define _CPANELSTYLEFLASH_H_

#include "cgui.h"

class CManagerWarriors;

///////////////////////////////////////////////////////////////////////////////
//  CPanelStyleFlash
//
//  The flash that shows the style the player just took: the declaration the
//  style panel needs.
///////////////////////////////////////////////////////////////////////////////

class CPanelStyleFlash : public CGuiPanel
{
public:
    CPanelStyleFlash(CManagerWarriors* pManager);

    void Flash(CResRef cIcon, CGuiExtent cExtent);
};

#endif

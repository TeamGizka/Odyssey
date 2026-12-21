#ifndef _CPANELSTYLEFLASH_H_
#define _CPANELSTYLEFLASH_H_

#include "cgui.h"
#include "cguicontrol.h"

class CManagerWarriors;

///////////////////////////////////////////////////////////////////////////////
//  CPanelStyleFlash
//
//  The flash that shows the style the player just took (708 bytes).
///////////////////////////////////////////////////////////////////////////////

class CPanelStyleFlash : public CGuiPanel
{
public:
    CPanelStyleFlash(CManagerWarriors* pManager);

    void Flash(CResRef cIcon, CGuiExtent cExtent);

    CGuiLabel m_lblFlash;                   // +212, not in the layout
};

#endif

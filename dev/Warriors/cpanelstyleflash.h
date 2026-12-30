#ifndef _CPANELSTYLEFLASH_H_
#define _CPANELSTYLEFLASH_H_

#include "cgui.h"
#include "cguicontrol.h"

class CManagerWarriors;

//
//
//
//
//

class CPanelStyleFlash : public CGuiPanel
{
public:
    CPanelStyleFlash(CManagerWarriors* pManager);

    void Flash(CResRef cIcon, CGuiExtent cExtent);

    CGuiLabel m_lblFlash;                   // +212
};

#endif

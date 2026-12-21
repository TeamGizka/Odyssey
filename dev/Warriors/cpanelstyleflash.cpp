///////////////////////////////////////////////////////////////////////////////
//  cpanelstyleflash.cpp
//
//  The flash that shows the style the player just took.
///////////////////////////////////////////////////////////////////////////////

#include "exobase.h"
#include "cpanelstyleflash.h"
#include "cguimanager.h"

// PC 0x00586730
CPanelStyleFlash::CPanelStyleFlash(CManagerWarriors* pManager)
    : CGuiPanel(pManager)
{
    StartLoadFromLayout("styleflash");
    StopLoadFromLayout();
}

// TODO 0x00586820 void CPanelStyleFlash::Flash(CResRef cIcon, CGuiExtent cExtent)

#ifndef _CPANELCOMBATSTYLESWITCHERBIG_H_
#define _CPANELCOMBATSTYLESWITCHERBIG_H_

///////////////////////////////////////////////////////////////////////////////
//  cpanelcombatstyleswitcherbig.h
//
//  The style wheel that stays while the trigger is held.
///////////////////////////////////////////////////////////////////////////////

#include "cgui.h"
#include "cguicontrol.h"

class CManagerWarriors;

class CPanelStyleSwitchBig : public CGuiPanel
{
public:
    CPanelStyleSwitchBig(CManagerWarriors* pManager);

    void OnTriggerRelease(CGuiControl* pControl, long nParam);


};

#endif

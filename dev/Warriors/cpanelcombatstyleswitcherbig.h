#ifndef _CPANELCOMBATSTYLESWITCHERBIG_H_
#define _CPANELCOMBATSTYLESWITCHERBIG_H_

//
//
//
//
//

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

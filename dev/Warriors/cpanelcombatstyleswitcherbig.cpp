///////////////////////////////////////////////////////////////////////////////
//  cpanelcombatstyleswitcherbig.cpp
//
//  The style wheel that stays while the trigger is held.
///////////////////////////////////////////////////////////////////////////////

#include "exobase.h"
#include "cguimanager.h"
#include "cpanelcombatstyleswitcherbig.h"
#include "cappbase.h"

// PC 0x00543440
void CPanelStyleSwitchBig::OnTriggerRelease(CGuiControl* pControl, long nParam)
{
    if (nParam == 2)
    {
        g_pAppBase->GetGuiManager()->DeletePanel(PANEL_STYLE_SWITCH_BIG);
        g_pAppBase->SetGamePaused(FALSE, FALSE);
    }
}

// PC 0x00543480
CPanelStyleSwitchBig::CPanelStyleSwitchBig(CManagerWarriors* pManager)
    : CGuiPanel(pManager)
{
    StartLoadFromLayout("styleswitchbig");
    AddEvent(GUIEVENT_RTRIGGER, this, (PFNGUIEVENT)&CPanelStyleSwitchBig::OnTriggerRelease);
    StopLoadFromLayout();
}

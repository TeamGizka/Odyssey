///////////////////////////////////////////////////////////////////////////////
//  cpanelcutsceneskip.cpp
//
//  The prompt that tells the player a cutscene can be skipped.
///////////////////////////////////////////////////////////////////////////////

#include "exobase.h"
#include "cguimanager.h"
#include "cpanelcutsceneskip.h"

// PC 0x0054F360
CPanelCutsceneSkip::CPanelCutsceneSkip(CManagerWarriors* pManager)
    : CGuiPanel(pManager)
{
    StartLoadFromLayout("cut_skip");
    InitControl(m_lblXButton, "lXButton", TRUE);
    InitControl(m_lblXText, "lXText", TRUE);
    StopLoadFromLayout();
}

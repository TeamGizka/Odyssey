#ifndef _CPANELCUTSCENESKIP_H_
#define _CPANELCUTSCENESKIP_H_

///////////////////////////////////////////////////////////////////////////////
//  cpanelcutsceneskip.h
//
//  The prompt that tells the player a cutscene can be skipped.
///////////////////////////////////////////////////////////////////////////////

#include "cgui.h"
#include "cguicontrol.h"

class CManagerWarriors;

class CPanelCutsceneSkip : public CGuiPanel
{
public:
    CPanelCutsceneSkip(CManagerWarriors* pManager);

    CGuiLabel m_lblXButton;                 // +212
    CGuiLabel m_lblXText;                   // +708
};

#endif

#ifndef _CPANELCUTSCENESKIP_H_
#define _CPANELCUTSCENESKIP_H_

//
//
//
//
//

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

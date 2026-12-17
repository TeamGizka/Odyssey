#ifndef _CPANELCUTSCENESKIP_H_
#define _CPANELCUTSCENESKIP_H_

///////////////////////////////////////////////////////////////////////////////
//  cpanelcutsceneskip.h
//
//  The prompt that tells the player a cutscene can be skipped.
///////////////////////////////////////////////////////////////////////////////

#include "cgui.h"

class CPanelCutsceneSkip : public CGuiPanel
{
public:
    CPanelCutsceneSkip(CManagerWarriors* pManager);
    virtual ~CPanelCutsceneSkip();

    CGuiLabel m_lblXButton;                 // +212
    CGuiLabel m_lblXText;                   // +708
};

#endif

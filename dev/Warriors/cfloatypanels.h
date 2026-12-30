#ifndef _CFLOATYPANELS_H_
#define _CFLOATYPANELS_H_

//
//
//
//
//

#include "cguicontrol.h"

class CManagerWarriors;

class CPanelFloaty : public CGuiPanel
{
public:
    CPanelFloaty(CManagerWarriors* pManager);
    virtual void Draw(float fElapsed);

    BOOL m_bDrawOverInGameLoop;              // +212
};

#endif

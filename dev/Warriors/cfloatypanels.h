#ifndef _CFLOATYPANELS_H_
#define _CFLOATYPANELS_H_

///////////////////////////////////////////////////////////////////////////////
//  cfloatypanels.h
//
//  The panels that float over the game: hidden under the in-game pages.
///////////////////////////////////////////////////////////////////////////////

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

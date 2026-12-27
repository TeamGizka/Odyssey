#ifndef _CPANELE3FOCUSMODE_H_
#define _CPANELE3FOCUSMODE_H_

///////////////////////////////////////////////////////////////////////////////
//  cpanele3focusmode.h
//
//  The names of the buttons while the game is in focus mode or free target mode.
///////////////////////////////////////////////////////////////////////////////

#include "cgui.h"
#include "cguicontrol.h"

class CManagerWarriors;

class CPanelE3FocusMode : public CGuiPanel
{
public:
    CPanelE3FocusMode(CManagerWarriors* pManager);
    virtual void Draw(float fElapsed);

    CGuiLabel m_lblText;                    // +212
    CGuiLabel m_lblTextShadow;              // +708
    CGuiLabel m_lblY;                       // +1204
    CGuiLabel m_lblYText;                   // +1700
    CGuiLabel m_lblYTextShadow;             // +2196
};

class CPanelFreeTargetMode : public CGuiPanel
{
public:
    CPanelFreeTargetMode(CManagerWarriors* pManager);
    virtual void Draw(float fElapsed);

    CGuiLabel m_lblText;                    // +212
    CGuiLabel m_lblExit;                    // +708
    CGuiLabel m_lblTextShadow;              // +1204
    CGuiLabel m_lblExitShadow;              // +1700
};

#endif

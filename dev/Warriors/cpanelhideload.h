#ifndef _CPANELHIDELOAD_H_
#define _CPANELHIDELOAD_H_

///////////////////////////////////////////////////////////////////////////////
//  cpanelhideload.h
//
//  The panel that hides the screen while a load runs.
///////////////////////////////////////////////////////////////////////////////

#include "cgui.h"
#include "cguicontrol.h"
#include "cgamepause.h"

class CManagerWarriors;

class CPanelHideLoad : public CGuiPanel
{
public:
    CPanelHideLoad(CManagerWarriors* pManager);

    void Run(float fDelay, BOOL bDelete);

    CGuiProgressBar m_pbMain;               // +212
    CGuiLabel m_lblLLoading;                // +768
    CGamePause m_cGamePause;                // +1264
};

#endif

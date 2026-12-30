#ifndef _CPANELSPLASHSCREENS_H_
#define _CPANELSPLASHSCREENS_H_

#include "cguicontrol.h"
#include "cguimanager.h"

//
//
//
//
//
//

class CPanelSplashScreens : public CGuiPanel
{
public:
    CPanelSplashScreens(CManagerWarriors* pManager, const CResRef& c2DA);
    virtual ~CPanelSplashScreens();
    virtual void Draw(float fElapsed);

    void OnSkip(CGuiControl* pControl, long nParam);
    void DisplayCurrent();

    int m_nCurrent;                         // +212
    unsigned __int64 m_nEndUpdate;          // +216
    BOOL m_bSkippable;                      // +224
    BOOL m_bMusicStopped;                   // +228
    C2DA* m_p2DA;                           // +232
};

// PC 0x0047A3E0
inline void CManagerWarriors::ShowSplashScreens(const CResRef& c2DA)
{
    m_pSplashScreens = new CPanelSplashScreens(this, c2DA);
    AddPanel(m_pSplashScreens, GUI_PANEL_FLAG_PUSH_MODAL, TRUE);
}

#endif

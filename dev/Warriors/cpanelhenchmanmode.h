#ifndef _CPANELHENCHMANMODE_H_
#define _CPANELHENCHMANMODE_H_

///////////////////////////////////////////////////////////////////////////////
//  cpanelhenchmanmode.h
//
//  The list of the ways the henchman can fight.
///////////////////////////////////////////////////////////////////////////////

#include "cgui.h"
#include "cguicontrol.h"
#include "cgamepause.h"

class CManagerWarriors;

class CPanelHenchmanMode : public CGuiPanel
{
public:
    CPanelHenchmanMode(CManagerWarriors* pManager);

    void OnCancel(CGuiControl* pControl, long nParam);
    void AddEventOk(int, CGuiObject* pObject, PFNGUIEVENT pfnEvent);
    int GetSelectedMode();
    void OnOk(CGuiControl* pControl, long nParam);
    void ResizeToIdeal();
    void SetHenchman(int nHenchman);
    void Shutdown();

    CGamePause m_cGamePause;                // +212
    CGuiListBox m_lbModes;                  // +216
    CGuiLabel m_lblOk;                      // +1572
    CGuiLabel m_lblOkText;                  // +2068
    CGuiLabel m_lblCancel;                  // +2564
    CGuiLabel m_lblCancelText;              // +3060
    CGuiLabel m_lblTitle;                   // +3556
};

#endif

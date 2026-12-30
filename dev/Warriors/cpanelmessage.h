#ifndef _CPANELMESSAGE_H_
#define _CPANELMESSAGE_H_

#include "cgui.h"
#include "cguicontrol.h"
#include "cguimanager.h"
#include "../exosound/exosound.h"

///////////////////////////////////////////////////////////////////////////////
//  CPanelMessage
//
//  The review of the messages of the game (5572 bytes).
///////////////////////////////////////////////////////////////////////////////

class CPanelMessage : public CGuiPanel
{
public:
    CPanelMessage(CManagerWarriors* pManager);
    virtual ~CPanelMessage();

    void OnSelectButton(CGuiControl* pControl, long nParam);
    void OnEnter(CGuiControl* pControl, long nParam);
    void OnExit(CGuiControl* pControl, long nParam);
    void OnBackButton(CGuiControl* pControl, long nParam);
    void OnListUp(CGuiControl* pControl, long nParam);
    void OnListDown(CGuiControl* pControl, long nParam);
    void OnPageUp(CGuiControl* pControl, long nParam);
    void OnPageDown(CGuiControl* pControl, long nParam);
    CGuiButton* GetButtonFromIndex(int nIndex);
    void OnButtonEnter(CGuiControl* pControl, long nParam);
    void OnButtonExit(CGuiControl* pControl, long nParam);

    CGuiButton m_btnHear;                   // +212
    CGuiButton m_btnBack;                   // +920
    CGuiLabel m_lblTitle;                   // +1628
    CGuiListBox m_lbChoices;                // +2124
    CGuiLabel m_lblHearIcon;                // +3480, not in the layout of the PC
    CGuiLabel m_lblHearText;                // +3976
    CGuiLabel m_lblBackIcon;                // +4472
    CGuiLabel m_lblBackText;                // +4968
    CVOSoundBank* m_pVOSoundBank;           // +5464
    CSoundCue m_cSoundCue;                  // +5468
    Vector m_vHilightColor;                 // +5560
};

inline void CManagerWarriors::ShowMessagePanel()
{
    m_pPanel124 = new CPanelMessage(this);
    AddPanel(m_pPanel124, GUI_PANEL_FLAG_PUSH_MODAL, TRUE);
}

#endif

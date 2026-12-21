#ifndef _CPANELMASTER_H_
#define _CPANELMASTER_H_

#include "exobase.h"
#include "cgui.h"
#include "cguicontrol.h"

class CManagerWarriors;
class CPanelCharacterSelect;

///////////////////////////////////////////////////////////////////////////////
//  cpanelmaster.h
//
//  The panel that starts a Jade Master game from a finished game (11636 bytes).
///////////////////////////////////////////////////////////////////////////////

class CPanelMaster : public CGuiPanel
{
public:
    CPanelMaster(CManagerWarriors* pManager);

    void OnCancel(CGuiControl* pControl, long nParam);
    void OnAccept(CGuiControl* pControl, long nParam);
    void OnEnter(CGuiControl* pControl, long nParam);
    void OnGameChange(CGuiControl* pControl, long nParam);
    void OnAcceptConfirm(CGuiControl* pControl, long nParam);
    void OnErrorClose(CGuiControl* pControl, long nParam);
    void OnControlUp(CGuiControl* pControl, long nParam);
    void OnControlDown(CGuiControl* pControl, long nParam);
    void OnStyles(CGuiControl* pControl, long nParam);
    void FillGamesList();
    void ShowError(unsigned int nStrRef);
    void ShowError(CExoString sError);

    CGuiLabel m_lblTitle;                   // +212
    CGuiLabel m_lblInstructions;            // +708
    CGuiListBox m_lbGames;                  // +1204
    CGuiButton m_btnAccept;                 // +2560
    CGuiButton m_btnCancel;                 // +3268
    CGuiButton m_btnStyles;                 // +3976
    CGuiLabel m_lblBody;                    // +4684
    CGuiLabel m_lblHealth;                  // +5180
    CGuiLabel m_lblSpirit;                  // +5676
    CGuiLabel m_lblChi;                     // +6172
    CGuiLabel m_lblMind;                    // +6668
    CGuiLabel m_lblFocus;                   // +7164
    CGuiLabel m_lblBodyStat;                // +7660
    CGuiLabel m_lblHealthStat;              // +8156
    CGuiLabel m_lblSpiritStat;              // +8652
    CGuiLabel m_lblChiStat;                 // +9148
    CGuiLabel m_lblMindStat;                // +9644
    CGuiLabel m_lblFocusStat;               // +10140
    CGuiLabel m_lblAlignment;               // +10636
    CGuiLabel m_lblSilver;                  // +11132
    int m_nCurrentPlayer;                   // +11628, the character chosen before
    CPanelCharacterSelect* m_pCharacterSelect; // +11632
};

#endif

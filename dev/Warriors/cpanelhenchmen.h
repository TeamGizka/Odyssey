#ifndef _CPANELHENCHMEN_H_
#define _CPANELHENCHMEN_H_

#include "cgui.h"
#include "cguicontrol.h"
#include "cplayercreature.h"

class CManagerWarriors;

///////////////////////////////////////////////////////////////////////////////
//  CPanelHenchmen
//
//  The followers screen (16084 bytes).
///////////////////////////////////////////////////////////////////////////////

class CPanelHenchmen : public CGuiPanel
{
public:
    CPanelHenchmen(CManagerWarriors* pManager);

    void OnRightUp(CGuiControl* pControl, long nParam);
    void OnRightDown(CGuiControl* pControl, long nParam);
    void OnPageUp(CGuiControl* pControl, long nParam);
    void OnPageDown(CGuiControl* pControl, long nParam);
    void OnHenchModeChange(CGuiControl* pControl, long nParam);
    void OnEnter(CGuiControl* pControl, long nParam);
    void OnSelect(CGuiControl* pControl, long nParam);
    void SetupPortraits();
    void UpdateSelectedLabel();
    void SetDescription(int nHenchman);
    void ChangePanelHenchIdToConvolutedGameHenchIdAndSubId(int nPanelHenchman, int* pHenchman, int* pSubtype);
    BOOL CanChangeCombatMode(int nPanelHenchman);
    void UpdateCombatModeLabel(int nPanelHenchman);
    void OnX(CGuiControl* pControl, long nParam);

    CGuiLabel m_lblTitle;                   // +212
    CGuiButton m_btnHenchman[PLAYER_NUM_HENCHMEN];// +708, by the column GUIIndex
    CGuiButton m_btnNoHenchman;             // +9912
    CGuiButton m_btnAttack;                 // +10620
    CGuiButton m_btnSupport;                // +11328
    CGuiButton m_btnBack;                   // +12036
    CGuiLabel m_lblSelect;                  // +12744
    CGuiLabel m_lblMode;                    // +13240
    CGuiListBox m_lbDesc;                   // +13736
    CGuiLabel m_lblLegend;                  // +15092
    CGuiLabel m_lblHen;                     // +15588

    static CSoundCue m_cQuoteCue;
};

#endif

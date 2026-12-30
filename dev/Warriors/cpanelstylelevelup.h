#ifndef _CPANELSTYLELEVELUP_H_
#define _CPANELSTYLELEVELUP_H_

#include "cgui.h"
#include "cguicontrol.h"
#include "cguimanager.h"
#include "cflashinggem.h"
#include "cstyledescriptor.h"

class CManagerWarriors;
class C2DA;

///////////////////////////////////////////////////////////////////////////////
//  cpanelstylelevelup.h
//
//  The level up of a style: the player spends style points on the choices of
//  each level.
///////////////////////////////////////////////////////////////////////////////

// The gems of the three rows on the page
#define STYLELEVELUP_NUM_GEMS       15

// The rows of the page below the three rows of choices
#define STYLELEVELUP_ROW_DESC       3
#define STYLELEVELUP_ROW_BACK       4

///////////////////////////////////////////////////////////////////////////////
//  CPanelStyleLevelUp
///////////////////////////////////////////////////////////////////////////////
class CPanelStyleLevelUp : public CGuiPanel
{
public:
    CPanelStyleLevelUp(CManagerWarriors* pManager, CStyleDescriptorSimple* pStyle);

    void OnBackButton(CGuiControl* pControl, long nParam);
    void OnEnter(CGuiControl* pControl, long nParam);
    void OnPageUp(CGuiControl* pControl, long nParam);
    void OnPageDown(CGuiControl* pControl, long nParam);
    void PulseSelection(int nColumn, int nRow);
    void OnActionButton(CGuiControl* pControl, long nParam);
    void OnUp(CGuiControl* pControl, long nParam);
    void OnDown(CGuiControl* pControl, long nParam);
    void OnLeft(CGuiControl* pControl, long nParam);
    void OnRight(CGuiControl* pControl, long nParam);
    void OnRDown(CGuiControl* pControl, long nParam);
    void OnRUp(CGuiControl* pControl, long nParam);
    void UpdateList(int nX, int nY);
    void SetupListFromCurrentRow();
    void SetupDescription();
    void UpdatePointsAvailable();
    int SetupRow(unsigned char nLevel, CGuiLabel& lblOption,
                 CGuiButton& btnChoice1, CGuiButton& btnChoice2,
                 CGuiButton& btnChoice3, CGuiButton& btnChoice4,
                 CGuiButton& btnChoice5);
    void SetCostText(int nColumn, int nRow);
    void SetDescription(int nColumn, int nRow);
    BOOL CanToggleState(unsigned long& nStrRef);
    void DisplayErrorMessage(unsigned long nStrRef);
    int GetState(int nRow, int nColumn);
    void OnErrorMessageConfirmation(CGuiControl* pControl, long nParam);
    void OnExitConfirmationSave(CGuiControl* pControl, long nParam);
    void OnExitConfirmationQuit(CGuiControl* pControl, long nParam);
    void OnDescriptionButton(CGuiControl* pControl, long nParam);

    C2DA* m_pLevelUp2DA;                    // +212
    CGuiLabel m_lblStyleName;               // +216
    CGuiLabel m_lblOption1;                 // +712
    CGuiLabel m_lblOption2;                 // +1208
    CGuiLabel m_lblOption3;                 // +1704
    CGuiLabel m_lblDescription;             // +2200
    CGuiLabel m_lblPoints;                  // +2696
    CGuiLabel m_lblPointsNum;               // +3192
    CGuiLabel m_lblCost;                    // +3688
    CGuiLabel m_lblCostNum;                 // +4184
    CGuiListBox m_lbDesc;                   // +4680
    CGuiButton m_btnBack;                   // +6036
    CGuiLabel m_lblPower;                   // +6744
    CGuiLabel m_lblSpeed;                   // +7240
    CGuiLabel m_lblRange;                   // +7736
    CGuiLabel m_lblSpecial;                 // +8232
    CExoArrayList<CFlashingGem> m_lGems;    // +8728
    CGuiProgressBar m_pbPower;              // +8740
    CGuiProgressBar m_pbSpeed;              // +9296
    CGuiProgressBar m_pbRange;              // +9852
    CGuiProgressBar m_pbSpecial;            // +10408
    CGuiButton m_btnUp;                     // +10964
    CGuiButton m_btnDown;                   // +11672
    CStyleDescriptorSimple* m_pStyle;       // +12380
    CStyleDescriptorSimple m_cStyle;        // +12384
    int m_nColumn;                          // +12584
    int m_nRow;                             // +12588
    unsigned char m_nTopRow;                // +12592
    int m_nPointsAvailable;                 // +12596
    int m_nNumRows;                         // +12600
    int m_nStartPoints;                     // +12604
};

// PC 0x00533C80
inline void CManagerWarriors::NewStyleLevelUp(CStyleDescriptorSimple* pStyle)
{
    m_pStyleLevelUp = new CPanelStyleLevelUp(this, pStyle);
    AddPanel(m_pStyleLevelUp, GUI_PANEL_FLAG_PUSH_MODAL, TRUE);
    CGuiPanel* pPanel = m_pStyleLevelUp;
    pPanel->m_bWantsInput = TRUE;
    pPanel->SetVisible(pPanel->m_bVisible);
}

#endif

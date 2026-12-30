///////////////////////////////////////////////////////////////////////////////
//  cpanelamulet2.h
//
//  The panels of the Dragon Amulet: the gems it holds and the player's
//  statistics.
///////////////////////////////////////////////////////////////////////////////

#ifndef _CPANELAMULET2_H_
#define _CPANELAMULET2_H_

#include "cgui.h"
#include "cguicontrol.h"
#include "cflashinggem.h"

class CAmulet;
class CInputTypeManager;
class CGem;
class CManagerWarriors;

// The controls taken out of a list, deleted after the input of the frame
extern CExoArrayList<CGuiControl*> g_guiDeleteList;

///////////////////////////////////////////////////////////////////////////////
//  CGuiEquipableGemButton
//
//  A gem of the list, with the mark of the amulet before its icon.
///////////////////////////////////////////////////////////////////////////////
class CGuiEquipableGemButton : public CGuiIconTextButton
{
public:
    CGuiEquipableGemButton();
    // PC 0x00534650
    virtual void Draw(float fElapsed)
    {
        CGuiIconTextButton::Draw(fElapsed);
        m_cAmuletIcon.Draw(fElapsed);
    }
    // PC 0x00534680
    virtual void SetExtent(const CGuiExtent& cExtent)
    {
        CGuiExtent cButton = cExtent;
        int nLeft = cExtent.m_nLeft;
        CGuiExtent cIcon = m_cAmuletIcon.m_cExtent;
        cButton.m_nLeft += cIcon.m_nWidth;
        cButton.m_nWidth -= cIcon.m_nWidth;
        CGuiIconTextButton::SetExtent(cButton);
        cIcon = m_cIcon.m_cExtent;
        cIcon.m_nLeft = nLeft;
        m_cAmuletIcon.SetExtent(cIcon);
    }

    CGuiBorder m_cAmuletIcon;               // +1300
};

///////////////////////////////////////////////////////////////////////////////
//  CPanelAmuletBase
///////////////////////////////////////////////////////////////////////////////
class CPanelAmuletBase : public CGuiPanel
{
public:
    CPanelAmuletBase(CManagerWarriors* pManager);
    virtual ~CPanelAmuletBase();
    virtual void HandleInputEvent(int nEvent, long nParam);

    void Refresh(BOOL bSelectNext);
    void LoadGemList();
    void LoadAmulet();
    CGuiEquipableGemButton* CreateGemControl(CGem* pGem, BOOL bEquipped);
    CGem* GetGemFromListboxControl(CGuiControl* pControl, BOOL* pbEquipped);
    void SetDescription(unsigned long nStrRef);
    void SetTotalGemsText();
    void SetUsedSlotsText();

    void OnSelectGem(CGuiControl* pControl, long nParam);
    void OnEquipButtonPress(CGuiControl* pControl, long nParam);
    void OnGoToCharStats(CGuiControl* pControl, long nParam);
    void OnReorderButtonPress(CGuiControl* pControl, long nParam);
    void OnReorderConfirmed(CGuiControl* pControl, long nParam);
    void SetAsStandAloneGUI();

    CGuiListBox m_lbGems;                       // +212
    CGuiLabel m_lblAmulet;                      // +1568
    CGuiLabel m_lblDescription;                 // +2064
    CGuiListBox m_lbDescription;                // +2560
    CGuiLabel m_lblTitle;                       // +3916
    CGuiLabel m_lblLegend;                      // +4412
    CGuiLabel m_lblAmu;                         // +4908
    CGuiLabel m_lblNoAmulet;                    // +5404
    CGuiLabel m_lblGemList;                     // +5900
    CGuiLabel m_lblSelect;                      // +6396
    CGuiLabel m_lblSelectText;                  // +6892
    CGuiLabel m_lblButtonB;                     // +7388
    CGuiLabel m_lblButtonBText;                 // +7884
    CGuiLabel m_lblOrganize;                    // +8380
    CGuiLabel m_lblOrganizeText;                // +8876
    CGuiLabel m_lblStats;                       // +9372
    CGuiLabel m_lblStatsText;                   // +9868
    CGuiLabel m_lblGemDsc;                      // +10364
    CGuiLabel m_lblReserved10860;               // +10860, not named yet
    CGuiLabel m_lblReserved11356;               // +11356, not named yet
    CGuiLabel m_lblTotalText;                   // +11852
    CGuiLabel m_lblUsedText;                    // +12348
    CGuiControl* m_pLastSelected;               // +12844
    CFlashingGem* m_pGemSlots;                  // +12848
    float m_fPulsePeriod;                       // +12852
    int m_nNumSlots;                            // +12856
    CAmulet* m_pAmulet;                         // +12860
    CInputTypeManager* m_pInputTypeManager;     // +12864, set when a script shows the panel
    CExoString m_sExitScript;                   // +12868
};

///////////////////////////////////////////////////////////////////////////////
//  CPanelAmuletStats
///////////////////////////////////////////////////////////////////////////////
class CPanelAmuletStats : public CPanelAmuletBase
{
public:
    CPanelAmuletStats(CManagerWarriors* pManager);

    void DisplayStats();
    void OnBackButton(CGuiControl* pControl, long nParam);
    void OnEnter(CGuiControl* pControl, long nParam);
    void OnExit(CGuiControl* pControl, long nParam);
    void OnListDown(CGuiControl* pControl, long nParam);
    void OnListUp(CGuiControl* pControl, long nParam);

    CGuiButton m_btnBack;                       // +12880
    CGuiLabel m_lblBack;                        // +13588
    CGuiLabel m_lblBackText;                    // +14084
    CGuiLabel m_lblBaseScores;                  // +14580
    CGuiLabel m_lblBody;                        // +15076
    CGuiLabel m_lblHealth;                      // +15572
    CGuiLabel m_lblSpirit;                      // +16068
    CGuiLabel m_lblChi;                         // +16564
    CGuiLabel m_lblMind;                        // +17060
    CGuiLabel m_lblFocus;                       // +17556
    CGuiLabel m_lblStatsTitle;                  // +18052
    CGuiLabel m_lblCharm1;                      // +18548
    CGuiLabel m_lblCharm2;                      // +19044
    CGuiLabel m_lblIntui1;                      // +19540
    CGuiLabel m_lblIntui2;                      // +20036
    CGuiLabel m_lblIntimi1;                     // +20532
    CGuiLabel m_lblIntimi2;                     // +21028
    CGuiLabel m_lblCharm;                       // +21524
    CGuiLabel m_lblIntui;                       // +22020
    CGuiLabel m_lblIntimi;                      // +22516
    CGuiLabel m_lblBodyDisplay;                 // +23012
    CGuiLabel m_lblHealthDisp;                  // +23508
    CGuiLabel m_lblSpiritDisp;                  // +24004
    CGuiLabel m_lblChiDisplay;                  // +24500
    CGuiLabel m_lblMindDisplay;                 // +24996
    CGuiLabel m_lblFocusDisp;                   // +25492
    CGuiLabel m_lblCharm1Score;                 // +25988
    CGuiLabel m_lblCharm2Score;                 // +26484
    CGuiLabel m_lblIntui1Score;                 // +26980
    CGuiLabel m_lblIntui2Score;                 // +27476
    CGuiLabel m_lblIntimi1Score;                // +27972
    CGuiLabel m_lblIntimi2Score;                // +28468
    CGuiLabel m_lblNumCharm;                    // +28964
    CGuiLabel m_lblNumIntui;                    // +29460
    CGuiLabel m_lblNumIntimi;                   // +29956
};

///////////////////////////////////////////////////////////////////////////////
//  CPanelAmulet2
///////////////////////////////////////////////////////////////////////////////
class CPanelAmulet2 : public CPanelAmuletBase
{
public:
    CPanelAmulet2(CManagerWarriors* pManager);

    void SetActiveButton(int nButton);
    void OnEnter(CGuiControl* pControl, long nParam);
    void OnExit(CGuiControl* pControl, long nParam);
    void OnListUp(CGuiControl* pControl, long nParam);
    void OnListDown(CGuiControl* pControl, long nParam);
    void OnPageUp(CGuiControl* pControl, long nParam);
    void OnPageDown(CGuiControl* pControl, long nParam);
    void OnButtonLeft(CGuiControl* pControl, long nParam);
    void OnButtonRight(CGuiControl* pControl, long nParam);

    CGuiButton m_btnSelect;                     // +12880
    CGuiButton m_btnStats;                      // +13588
    CGuiButton m_btnOrganize;                   // +14296
    CGuiButton m_btnBack;                       // +15004
    int m_nActiveButton;                        // +15712
};

#endif

#ifndef _CPANELCUSTOMSTATS_H_
#define _CPANELCUSTOMSTATS_H_

#include "cgui.h"
#include "cguicontrol.h"

class CManagerWarriors;
class CCustomizeData;

///////////////////////////////////////////////////////////////////////////////
//  CPanelCustomStats
//
//  The abilities of a character made by the player (16860 bytes).
///////////////////////////////////////////////////////////////////////////////

class CPanelCustomStats : public CGuiPanel
{
public:
    CPanelCustomStats(CManagerWarriors* pManager);
    virtual ~CPanelCustomStats();
    virtual void SetExtent(const CGuiExtent& cExtent);

    void OnA(CGuiControl* pControl, long nParam);
    void OnPageUp(CGuiControl* pControl, long nParam);
    void OnPageDown(CGuiControl* pControl, long nParam);
    void OnRStickUp(CGuiControl* pControl, long nParam);
    void OnRStickDown(CGuiControl* pControl, long nParam);
    void OnEnter(CGuiControl* pControl, long nParam);
    void OnHelp(CGuiControl* pControl, long nParam);
    void OnBackAccept(CGuiControl* pControl, long nParam);
    void OnB(CGuiControl* pControl, long nParam);
    void OnLeft(CGuiControl* pControl, long nParam);
    void OnRight(CGuiControl* pControl, long nParam);
    void OnMouseWheel(CGuiControl* pControl, long nParam);
    void OnArrowClick(CGuiControl* pControl, long nParam);
    void PlaceSelectButtons();
    void RefreshStatText();
    void AddAvailablePoints(int nPoints);
    void SetCustomData(CCustomizeData* pCustomData);
    void SetDescription(unsigned int nStrRef);
    void SetupProgressBars();
    BOOL MoveStat(int nPoints);
    void PlaceModelView();
    void GrabModelView();
    void ModifyAvailable(int);
    BOOL ProgressBarsAreModified();

    int m_nReserved212;                     // +212, not named yet
    CGuiLabel m_lblTitle;                   // +216
    CGuiLabel m_lblInstructions;            // +712
    CGuiListBox m_lbStatDesc;               // +1208
    CGuiLabel m_lblBody;                    // +2564
    CGuiLabel m_lblBodyScore;               // +3060
    CGuiLabel m_lblHealth;                  // +3556
    CGuiLabel m_lblHealthScore;             // +4052
    CGuiLabel m_lblMind;                    // +4548
    CGuiLabel m_lblMindScore;               // +5044
    CGuiLabel m_lblFocus;                   // +5540
    CGuiLabel m_lblFocusScore;              // +6036
    CGuiLabel m_lblSpirit;                  // +6532
    CGuiLabel m_lblSpiritScore;             // +7028
    CGuiLabel m_lblChi;                     // +7524
    CGuiLabel m_lblChiScore;                // +8020
    CGuiButton m_btnAccept;                 // +8516
    CGuiButton m_btnBack;                   // +9224
    CGuiButton m_btnHelp;                   // +9932
    CGuiButton m_btnBody;                   // +10640
    CGuiButton m_btnMind;                   // +11348
    CGuiButton m_btnSpirit;                 // +12056
    CGuiProgressBar m_pbBody;               // +12764
    CGuiProgressBar m_pbMind;               // +13320
    CGuiProgressBar m_pbSpirit;             // +13876
    CGuiLabel m_lblAvailable;               // +14432
    CGuiLabel m_lblAvailPoints;             // +14928
    CGuiButton m_btnArrowLeft;              // +15424
    CGuiButton m_btnArrowRight;             // +16132
    int m_nAvailablePoints;                 // +16840
    CExoString m_sAvailablePoints;          // +16844
    CCustomizeData* m_pCustomData;          // +16856
};

#endif

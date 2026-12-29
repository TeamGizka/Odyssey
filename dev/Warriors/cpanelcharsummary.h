#ifndef _CPANELCHARSUMMARY_H_
#define _CPANELCHARSUMMARY_H_

#include "cgui.h"
#include "cguicontrol.h"

class CManagerWarriors;

///////////////////////////////////////////////////////////////////////////////
//  CPanelCharSummary
//
//  The summary of the character before the game starts (17776 bytes).
///////////////////////////////////////////////////////////////////////////////

class CPanelCharSummary : public CGuiPanel
{
public:
    CPanelCharSummary(CGuiManager* pManager);
    virtual ~CPanelCharSummary();
    virtual void SetExtent(const CGuiExtent& cExtent);
    virtual void Draw(float fElapsed);
    virtual void Update(float fElapsed);

    void OnBackAccept(CGuiControl* pControl, long nParam);
    void OnOKButton(CGuiControl* pControl, long nParam);
    void OnRStick(CGuiControl* pControl, long nParam);
    void OnEnter(CGuiControl* pControl, long nParam);
    void OnPageUp(CGuiControl* pControl, long nParam);
    void OnPageDown(CGuiControl* pControl, long nParam);
    void OnBackButton(CGuiControl* pControl, long nParam);
    void SetBody(int nBody);
    void SetMind(int nMind);
    void SetSpirit(int nSpirit);
    void SetName(CExoString& sName);
    void SetStartingStyle(int nStyle1, int nStyle2);
    void SetType(unsigned long nStrRef);
    void PlaceModelView();
    int GetLoadingScreenSet();
    void SetupReboot();
    void Run();
    void GrabModelView();
    void OnHelp(CGuiControl* pControl, long nParam);
    void OnLStick(CGuiControl* pControl, long nParam);

    CGuiLabel m_lblTitle;                   // +212
    CGuiLabel m_lblName;                    // +708
    CGuiLabel m_lblBody;                    // +1204
    CGuiLabel m_lblMind;                    // +1700
    CGuiLabel m_lblSpirit;                  // +2196
    CGuiLabel m_lblBodyStat;                // +2692
    CGuiLabel m_lblMindStat;                // +3188
    CGuiLabel m_lblSpiritStat;              // +3684
    CGuiLabel m_lblHealth;                  // +4180
    CGuiLabel m_lblFocus;                   // +4676
    CGuiLabel m_lblChi;                     // +5172
    CGuiLabel m_lblHealthStat;              // +5668
    CGuiLabel m_lblFocusStat;               // +6164
    CGuiLabel m_lblChiStat;                 // +6660
    CGuiLabel m_lblReserved7156;            // +7156
    CGuiLabel m_lblStyleHeader1;            // +7652
    CGuiLabel m_lblStyleHeader2;            // +8148
    CGuiLabel m_lblModelBorder;             // +8644
    CGuiListBox m_lbDesc;                   // +9140
    CGuiLabel m_lblType;                    // +10496
    CGuiLabel m_lblTypeTitle;               // +10992
    CGuiLabel m_lblStartStyle;              // +11488
    CGuiLabel m_lblProgBack;                // +11984
    CGuiProgressBar m_pbBody;               // +12480
    CGuiProgressBar m_pbMind;               // +13036
    CGuiProgressBar m_pbSpirit;             // +13592
    CGuiButton m_btnAccept;                 // +14148
    CGuiButton m_btnBack;                   // +14856
    CGuiButton m_btnReserved15564;          // +15564
    CGuiLabel m_lblReserved16272;           // +16272
    CGuiLabel m_lblReserved16768;           // +16768
    CGuiLabel m_lblReserved17264;           // +17264
    int m_nAppearance;                      // +17760
    int m_nGender;                          // +17764
    BOOL m_bCustomCharacter;                 // +17768
    BOOL m_bStarting;                        // +17772, the game starts when the screen is black
};

#endif

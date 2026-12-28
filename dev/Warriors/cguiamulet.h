#ifndef _CGUIAMULET_H_
#define _CGUIAMULET_H_

///////////////////////////////////////////////////////////////////////////////
//  cguiamulet.h
//
//  The first panel of the amulet: every gem of the game on a page of
//  buttons and the open slots of the amulet beside it. The game shows
//  CPanelAmulet2 (cpanelamulet2.h) in its place.
///////////////////////////////////////////////////////////////////////////////

#include "cgui.h"
#include "cguicontrol.h"

class CAmulet;
class CInputTypeManager;
class CManagerWarriors;

// The page of the gems
#define AMULET_NUM_GEM_ROWS         9
#define AMULET_NUM_GEMS_IN_ROW      5

///////////////////////////////////////////////////////////////////////////////
//  CPanelAmulet
///////////////////////////////////////////////////////////////////////////////
class CPanelAmulet : public CGuiPanel
{
public:
    enum eMode
    {
        MODE_AMULET = 0,
        MODE_BACKPACK = 1,
        NUM_MODES
    };

    // Where the backpack stands in a mode and how fast it goes there
    struct CModeInfo
    {
        CGuiExtent m_cExtent;
        float m_fMoveTime;
        float m_fFadeTime;
    };

    CPanelAmulet(CManagerWarriors* pManager);
    virtual ~CPanelAmulet();
    virtual void HandleInputEvent(int nEvent, long nParam);
    virtual void Draw(float fElapsed);

    void InitStorage();
    void ClearStorage();
    void Read2daInfo();
    void SetAmuletType(int nType);
    void SetAmuletInfo();
    void SetInventoryHighlight();
    void CheckInventoryForOneGem(int nRow, int nColumn, int nGem);
    void UpdateAmuletIcons();
    void SetMode(eMode nMode, BOOL bAnimate, BOOL bForce);
    BOOL GetGemInfoString(int nGem);
    void RemovePopupInfo();
    void SetAsStandAloneGUI();

    void OnSelectInventoryButton(CGuiControl* pControl, long nParam);
    void OnEnterButton(CGuiControl* pControl, long nParam);
    void OnSwitchModeButton(CGuiControl* pControl, long nParam);
    void OnSelectOpenButton(CGuiControl* pControl, long nParam);
    void OnSelectPermanentButton(CGuiControl* pControl, long nParam);
    void OnExitButton(CGuiControl* pControl, long nParam);

    eMode m_nMode;
    CGuiLabel m_lblTitle;
    CGuiLabel m_lblReserved;                // not named yet, never read from the layout
    CGuiLabel m_lblAmulet;
    CGuiLabel m_lblInfoPopup;
    CGuiLabel m_lblBackpack;
    CGuiLabel m_lblNoAmulet;
    CGuiListBox m_lbCurrent;
    CGuiListBox m_lbSummary;
    CGuiButton** m_ppInventoryButtons;      // AMULET_NUM_GEM_ROWS rows
    CGuiButton* m_pPermanentButtons;
    CGuiButton* m_pOpenButtons;
    CAmulet* m_pAmulet;
    int m_nOpenSlot;
    int m_nInventoryGem;
    BOOL m_bStandAlone;
    CInputTypeManager* m_pInputTypeManager;
    CExoArrayList<CModeInfo*> m_lModes;
    int m_nReserved;                        // not named yet, never set
    CExoArrayList<int> m_lReserved;         // not named yet, never filled
};

#endif

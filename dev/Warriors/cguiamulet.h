#ifndef _CGUIAMULET_H_
#define _CGUIAMULET_H_

//
//
//
//
//
//
//

#include "cgui.h"
#include "cguicontrol.h"

class CAmulet;
class CInputTypeManager;
class CManagerWarriors;

//
#define AMULET_NUM_GEM_ROWS         9
#define AMULET_NUM_GEMS_IN_ROW      5

//
//
//
class CPanelAmulet : public CGuiPanel
{
public:
    enum eMode
    {
        MODE_AMULET = 0,
        MODE_BACKPACK = 1,
        NUM_MODES
    };

    //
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
    CGuiLabel m_lblHeader;
    CGuiLabel m_lblAmulet;
    CGuiLabel m_lblInfoPopup;
    CGuiLabel m_lblBackpack;
    CGuiLabel m_lblNoAmulet;
    CGuiListBox m_lbCurrent;
    CGuiListBox m_lbSummary;
    CGuiButton** m_ppInventoryButtons;
    CGuiButton* m_pPermanentButtons;
    CGuiButton* m_pOpenButtons;
    CAmulet* m_pAmulet;
    int m_nOpenSlot;
    int m_nInventoryGem;
    BOOL m_bStandAlone;
    CInputTypeManager* m_pInputTypeManager;
    CExoArrayList<CModeInfo*> m_lModes;
    int m_nCurrentMode;
    Vector m_vHighlightColor;
};

#endif

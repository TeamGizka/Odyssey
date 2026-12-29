#ifndef _CPANELSTORE_H_
#define _CPANELSTORE_H_

#include "cgui.h"
#include "cguicontrol.h"
#include "cgamepause.h"

class CManagerWarriors;
class CStore;
class CInventorySlot;
class CGameObject_Inventory;
class C2DA;

///////////////////////////////////////////////////////////////////////////////
//  cpanelstore.h
//
//  The store: the player's goods against the merchant's.
///////////////////////////////////////////////////////////////////////////////

///////////////////////////////////////////////////////////////////////////////
//  CPanelStore
///////////////////////////////////////////////////////////////////////////////
class CPanelStore : public CGuiPanel
{
public:
    enum eStoreMode
    {
        STORE_MODE_SELL = 0,
        STORE_MODE_BUY = 1
    };

    CPanelStore(CManagerWarriors* pManager);
    virtual ~CPanelStore();

    void OnEnter(CGuiControl* pControl, long nParam);
    void OnExit(CGuiControl* pControl, long nParam);
    void OnListUp(CGuiControl* pControl, long nParam);
    void OnListDown(CGuiControl* pControl, long nParam);
    void SetGold();
    void SetItemDescription(unsigned long nStrRef);
    void OnNoMoneyConfirmation(CGuiControl* pControl, long nParam);
    void OnRStick(CGuiControl* pControl, long nParam);
    void ClearItemInfo();
    void OnPageUp(CGuiControl* pControl, long nParam);
    void OnPageDown(CGuiControl* pControl, long nParam);
    void OnExitButton(CGuiControl* pControl, long nParam);
    void SetStore(CStore* pStore);
    void OnStoreItemSelect(CGuiControl* pControl, long nParam);
    void OnInvItemSelect(CGuiControl* pControl, long nParam);
    CGuiIconTextButton* CreateStoreListControl(CInventorySlot* pSlot);
    CGuiIconTextButton* CreatePlayerInvListControl(CInventorySlot* pSlot);
    CGuiIconTextButton* CreatePlayerInvGemListControl(unsigned short nItemId);
    void SetStoreItems();
    void SetPlayerInventoryItems();
    void PurchaseItem();
    void OnPurchaseConfirmation(CGuiControl* pControl, long nParam);
    void SellItem();
    void OnSellConfirmation(CGuiControl* pControl, long nParam);
    void OnSelectStoreButton(CGuiControl* pControl, long nParam);
    void OnSelectInvButton(CGuiControl* pControl, long nParam);
    void SetMode(eStoreMode eMode, float fDelay);
    void OnY(CGuiControl* pControl, long nParam);
    void OnB(CGuiControl* pControl, long nParam);
    void OnBackButton(CGuiControl* pControl, long nParam);

    BOOL m_bMadeHelpBar;                     // +212
    CGuiButton m_btnPurchase;               // +216
    CGuiButton m_btnD;                      // +924
    CGuiButton m_btnInv;                    // +1632
    CGuiButton m_btnExit;                   // +2340
    eStoreMode m_eMode;                     // +3048
    CGuiListBox m_lbPlayerInventory;        // +3052
    CGuiListBox m_lbStoreItems;             // +4408
    CGuiListBox m_lbDesc;                   // +5764
    CGuiLabel m_lblTitle;                   // +7120
    CGuiLabel m_lblPlayerInv;               // +7616
    CGuiLabel m_lblStoreInv;                // +8112
    CGuiLabel m_lblDescTitle;               // +8608
    CGuiLabel m_lblYourGoldTitle;           // +9104
    CGuiLabel m_lblStoreGoldTitle;          // +9600
    CGuiLabel m_lblPlayerSilverIcon;        // +10096
    CGuiLabel m_lblStoreSilverIcon;         // +10592
    CGuiLabel m_lblPlayerSilver;            // +11088
    CGuiLabel m_lblStoreSilver;             // +11584
    CGuiIconTextButton m_btnItem;           // +12080
    CGuiLabel m_lblLabelItemCost;           // +13380
    CGuiLabel m_lblLabelItemAvail;          // +13876
    CGuiLabel m_lblLabelItemInInv;          // +14372
    CGuiLabel m_lblItemCost;                // +14868
    CGuiLabel m_lblItemAvail;               // +15364
    CGuiLabel m_lblItemInInv;               // +15860
    CExoArrayList<int> m_lMarkedItems;      // +16356
    CStore* m_pStore;                       // +16368
    CGamePause m_cGamePause;                // +16372
    CGameObject_Inventory* m_pPlayerInventory; // +16376
    CGameObject_Inventory* m_pStoreInventory;  // +16380
    int m_nSelectedItem;                    // +16384
    int m_nSellPrice;                       // +16388
    C2DA* m_pChapterPrices;                 // +16392
};

#endif

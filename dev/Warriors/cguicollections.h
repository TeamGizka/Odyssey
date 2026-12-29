#ifndef _CGUICOLLECTIONS_H_
#define _CGUICOLLECTIONS_H_

#include "cgui.h"
#include "cguicontrol.h"

class CManagerWarriors;
class CInventorySlot;

///////////////////////////////////////////////////////////////////////////////
//  CPanelInventory
//
//  The inventory of the player: plot items, techniques and flyer upgrades.
///////////////////////////////////////////////////////////////////////////////

class CPanelInventory : public CGuiPanel
{
public:
    enum eFilter
    {
        FILTER_ALL = 1,
        FILTER_PLOT = 2,
        FILTER_TECHNIQUES = 3,
        FILTER_FLYER = 4
    };

    CPanelInventory(CManagerWarriors* pManager);
    virtual void Draw(float fElapsed);

    void OnListUp(CGuiControl* pControl, long nParam);
    void OnListDown(CGuiControl* pControl, long nParam);
    void OnPageUp(CGuiControl* pControl, long nParam);
    void OnPageDown(CGuiControl* pControl, long nParam);
    void OnA(CGuiControl* pControl, long nParam);
    void OnB(CGuiControl* pControl, long nParam);
    void OnRStick(CGuiControl* pControl, long nParam);
    void OnEnter(CGuiControl* pControl, long nParam);
    void OnExit(CGuiControl* pControl, long nParam);
    void SetTitle(unsigned long nStrRef);
    void SetDescription(unsigned long nStrRef);
    void CheckFilterButton();
    CGuiControl* CreateListControl(CInventorySlot* pSlot);
    void BuildItemList();
    void ApplyFilter(BOOL bNext);
    void AddFilter(eFilter nFilter);
    void RemoveFilter(CPanelInventory::eFilter);

    eFilter m_nFilter;                      // +212
    CGuiButton m_btnFilter;                 // +216
    CGuiButton m_btnBack;                   // +924
    CGuiLabel m_lblTitle;                   // +1632
    CGuiListBox m_lbItems;                  // +2128
    CGuiListBox m_lbDesc;                   // +3484
    CGuiLabel m_lblFilter;                  // +4840
    CGuiLabel m_lblA;                       // +5336
    CGuiLabel m_lblAText;                   // +5832
    CGuiLabel m_lblB;                       // +6328
    CGuiLabel m_lblBText;                   // +6824
    CGuiLabel m_lblFilterBack;              // +7320
    CExoArrayList<eFilter> m_lFilters;      // +7816
};

#endif

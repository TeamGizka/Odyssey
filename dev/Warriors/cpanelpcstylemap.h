#ifndef _CPANELPCSTYLEMAP_H_
#define _CPANELPCSTYLEMAP_H_

#include "cgui.h"
#include "cguicontrol.h"

class CManagerWarriors;
class CStyleDescriptor;

///////////////////////////////////////////////////////////////////////////////
//  cpanelpcstylemap.h
//
//  The page that maps the player's styles to the quick slots: the styles on
//  one side (icon and name), the ten quick slots on the other (key, icon and
//  name). A style and a slot chosen in either order make one mapping.
///////////////////////////////////////////////////////////////////////////////

// CPanelPcStyleMap::m_nSelectedStyle and m_nSelectedSlot when nothing is chosen
#define STYLEMAP_NO_SELECTION       -1

// The text of the quick slot rows that have no style
#define STYLEMAP_STRREF_EMPTY_SLOT  130067

///////////////////////////////////////////////////////////////////////////////
//  CPanelPcStyleMap
///////////////////////////////////////////////////////////////////////////////
class CPanelPcStyleMap : public CGuiPanel
{
public:
    CPanelPcStyleMap(CManagerWarriors* pManager);

    void OnDoneButton(CGuiControl* pControl, long nParam);
    void OnControlUp(CGuiControl* pControl, long nParam);
    void OnControlDown(CGuiControl* pControl, long nParam);
    void OnControlLeft(CGuiControl* pControl, long nParam);
    void OnControlRight(CGuiControl* pControl, long nParam);
    void OnEnter(CGuiControl* pControl, long nParam);
    void OnListScroll(CGuiControl* pControl, long nParam);
    void FillStyleLists();
    void FillQuickLists();
    void OnStyleActivate(CGuiControl* pControl, long nParam);
    void OnQuickActivate(CGuiControl* pControl, long nParam);
    void DoStyleRemap();
    void FadeList(CGuiListBox* pList, BOOL bEnable);
    void OnExit(CGuiControl* pControl, long nParam);

    BOOL m_bInOnEnter;                       // +212, OnEnter is running
    CGuiLabel m_lblTitle;                   // +216
    CGuiLabel m_lblAvailable;               // +712
    CGuiLabel m_lblMapped;                  // +1208
    CGuiListBox m_lbStyleIcons;             // +1704
    CGuiListBox m_lbStyleNames;             // +3060
    CGuiListBox m_lbQuickIcons;             // +4416
    CGuiListBox m_lbQuickNames;             // +5772
    CGuiListBox m_lbQuickMaps;              // +7128, the key of each slot
    CGuiButton m_btnDone;                   // +8484
    int m_nSelectedStyle;                   // +9192
    int m_nSelectedSlot;                    // +9196
    CExoArrayList<CStyleDescriptor*> m_lStyles; // +9200
};

#endif

#ifndef _CPANELPCSTYLEMAP_H_
#define _CPANELPCSTYLEMAP_H_

#include "cgui.h"
#include "cguicontrol.h"

class CManagerWarriors;
class CStyleDescriptor;

//
//
//
//
//
//
//

//
#define STYLEMAP_NO_SELECTION       -1

//
#define STYLEMAP_STRREF_EMPTY_SLOT  130067

//
//
//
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

    BOOL m_bInOnEnter;                      // +212
    CGuiLabel m_lblTitle;                   // +216
    CGuiLabel m_lblAvailable;               // +712
    CGuiLabel m_lblMapped;                  // +1208
    CGuiListBox m_lbStyleIcons;             // +1704
    CGuiListBox m_lbStyleNames;             // +3060
    CGuiListBox m_lbQuickIcons;             // +4416
    CGuiListBox m_lbQuickNames;             // +5772
    CGuiListBox m_lbQuickMaps;              // +7128
    CGuiButton m_btnDone;                   // +8484
    int m_nSelectedStyle;                   // +9192
    int m_nSelectedSlot;                    // +9196
    CExoArrayList<CStyleDescriptor*> m_lStyles; // +9200
};

#endif

#ifndef _CPANELPCSTYLES_H_
#define _CPANELPCSTYLES_H_

#include "cgui.h"
#include "cguicontrol.h"

class CManagerWarriors;
class CStyleDescriptor;

///////////////////////////////////////////////////////////////////////////////
//  cpanelpcstyles.h
//
//  The page of the player's styles: one row a style, in four list boxes that
//  scroll together (icon, name, school, mastery).
///////////////////////////////////////////////////////////////////////////////

// The list boxes of the page, one column of the style rows each
#define STYLE_LIST_ICONS            0
#define STYLE_LIST_NAMES            1
#define STYLE_LIST_SCHOOLS          2
#define STYLE_LIST_LEVELS           3
#define STYLE_NUM_LISTS             4

// The orders the list can be sorted in (CAppBase::m_nStyleSortMode)
#define STYLE_SORT_NONE             -1
#define STYLE_SORT_QUICK_MAPPING    0
#define STYLE_SORT_NAME             1
#define STYLE_SORT_SCHOOL           2
#define STYLE_SORT_MASTERY          3

// The columns of styletypes.2da
#define STYLETYPES_COLUMN_NAME          0
#define STYLETYPES_COLUMN_LEVELUP       1
#define STYLETYPES_COLUMN_DISPLAY       2
#define STYLETYPES_COLUMN_FILTERTEXT    3
#define STYLETYPES_COLUMN_FAVORITETEXT  4
#define STYLETYPES_COLUMN_ICON          5

// The style slots a player can map a style to from this page
#define STYLE_NUM_QUICK_SLOTS       4

///////////////////////////////////////////////////////////////////////////////
//  CPanelStyle
///////////////////////////////////////////////////////////////////////////////
class CPanelStyle : public CGuiPanel
{
public:
    static int m_nNumReminderCountdown;
    static int cm_nStyleRowHeight;

    CPanelStyle(CManagerWarriors* pManager, BOOL bInGame);
    ~CPanelStyle();
    virtual void PostCreation();

    void OnActionButton(CGuiControl* pControl, long nParam);
    void OnControlSelect(CGuiControl* pControl, long nParam);
    void OnMapStyles(CGuiControl* pControl, long nParam);
    // PC 0x0057B270
    void OnRStickUp(CGuiControl* pControl, long nParam)
    {
        if (nParam)
        {
            m_lbStances[STYLE_LIST_ICONS].HandleInputEvent(GUIEVENT_UP, nParam);
        }
    }
    // PC 0x0057B2A0
    void OnRStickDown(CGuiControl* pControl, long nParam)
    {
        if (nParam)
        {
            m_lbStances[STYLE_LIST_ICONS].HandleInputEvent(GUIEVENT_DOWN, nParam);
        }
    }
    // PC 0x0057B2D0
    void OnPageUp(CGuiControl* pControl, long nParam)
    {
        if (nParam)
        {
            m_lbStances[STYLE_LIST_ICONS].HandleInputEvent(GUIEVENT_PAGE_UP, nParam);
        }
    }
    // PC 0x0057B300
    void OnPageDown(CGuiControl* pControl, long nParam)
    {
        if (nParam)
        {
            m_lbStances[STYLE_LIST_ICONS].HandleInputEvent(GUIEVENT_PAGE_DOWN, nParam);
        }
    }
    int LoadPage();
    void ReportStylePoints();
    void PopulateListWithStyleID();
    void SortListByQuickMapping();
    void SortListByName();
    void SortListBySchool();
    void SortListByMastery();
    void CreateStyleRow(int nIndex, CExoArrayList<CGuiControl*>* plControls);
    void SortListsByFirstList(CExoArrayList<CExoString>& lKeys,
                              CExoArrayList<CStyleDescriptor*>& lStyles);
    void MapCurrentStyle(unsigned char nSlot);
    void OnBackButton(CGuiControl* pControl, long nParam);
    void Resort(CGuiControl* pControl, long nParam);
    void SetDescription(unsigned long);

    CGuiLabel m_lblUnused212;               // +212, never loaded
    CGuiLabel m_lblName;                    // +708
    CGuiLabel m_lblLevel;                   // +1204
    CGuiLabel m_lblSchool;                  // +1700
    CGuiLabel m_lblPoints;                  // +2196
    CGuiLabel m_lblFilter;                  // +2692, the order the list is sorted in
    CGuiListBox m_lbStances[STYLE_NUM_LISTS]; // +3188
    CGuiListBox m_lbDesc;                   // +8612
    CGuiLabel m_lblUnused9968;              // +9968, never loaded
    CGuiLabel m_lblAdvancementPoints;       // +10464
    CGuiLabel m_lblUnused10960;             // +10960, never loaded
    CGuiButton m_btnInfo;                   // +11456
    CGuiButton m_btnRemap;                  // +12164
    CGuiButton m_btnBack;                   // +12872
    CGuiLabel m_lblLegend;                  // +13580
    CGuiLabel m_lblStance;                  // +14076
    BOOL m_bInGame;                          // +14572
    int m_nReserved14576;                   // +14576, not named yet
    Vector m_vNormalColor;                  // +14580
    Vector m_vMappedColor;                  // +14592
    CExoArrayList<CStyleDescriptor*> m_lStyles; // +14604
    CExoArrayList<int> m_lReserved14616;    // +14616, not named yet
};

#endif

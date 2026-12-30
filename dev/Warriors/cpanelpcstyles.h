#ifndef _CPANELPCSTYLES_H_
#define _CPANELPCSTYLES_H_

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
#define STYLE_LIST_ICONS            0
#define STYLE_LIST_NAMES            1
#define STYLE_LIST_SCHOOLS          2
#define STYLE_LIST_LEVELS           3
#define STYLE_NUM_LISTS             4

//
#define STYLE_SORT_NONE             -1
#define STYLE_SORT_QUICK_MAPPING    0
#define STYLE_SORT_NAME             1
#define STYLE_SORT_SCHOOL           2
#define STYLE_SORT_MASTERY          3

//
#define STYLETYPES_COLUMN_NAME          0
#define STYLETYPES_COLUMN_LEVELUP       1
#define STYLETYPES_COLUMN_DISPLAY       2
#define STYLETYPES_COLUMN_FILTERTEXT    3
#define STYLETYPES_COLUMN_FAVORITETEXT  4
#define STYLETYPES_COLUMN_ICON          5

//
#define STYLE_NUM_QUICK_SLOTS       4

//
//
//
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
    void OnRStickUp(CGuiControl* pControl, long nParam);
    void OnRStickDown(CGuiControl* pControl, long nParam);
    void OnPageUp(CGuiControl* pControl, long nParam);
    void OnPageDown(CGuiControl* pControl, long nParam);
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
    void SetDescription(STRREF nStrRef);

    CGuiLabel m_lblTitle;                   // +212
    CGuiLabel m_lblName;                    // +708
    CGuiLabel m_lblLevel;                   // +1204
    CGuiLabel m_lblSchool;                  // +1700
    CGuiLabel m_lblPoints;                  // +2196
    CGuiLabel m_lblFilter;                  // +2692
    CGuiListBox m_lbStances[STYLE_NUM_LISTS]; // +3188
    CGuiListBox m_lbDesc;                   // +8612
    CGuiLabel m_lblDescription;             // +9968
    CGuiLabel m_lblAdvancementPoints;       // +10464
    CGuiLabel m_lblAdvancement;             // +10960
    CGuiButton m_btnInfo;                   // +11456
    CGuiButton m_btnRemap;                  // +12164
    CGuiButton m_btnBack;                   // +12872
    CGuiLabel m_lblLegend;                  // +13580
    CGuiLabel m_lblStance;                  // +14076
    BOOL m_bInGame;                         // +14572
    int m_nSelectedStyle;                   // +14576
    Vector m_vNormalColor;                  // +14580
    Vector m_vMappedColor;                  // +14592
    CExoArrayList<CStyleDescriptor*> m_lStyles; // +14604
    CExoArrayList<int> m_lStyleIndices;     // +14616
};

#endif

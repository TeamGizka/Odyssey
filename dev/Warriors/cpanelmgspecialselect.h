#ifndef _CPANELMGSPECIALSELECT_H_
#define _CPANELMGSPECIALSELECT_H_

#include "cguicontrol.h"
#include "exo2da.h"

#define MG_SPECIAL_SLOTS        3
#define MG_SPECIAL_WEAPONS      10

// The columns of mgweapons.2da
#define MGWEAPONS_COLUMN_NAME           16
#define MGWEAPONS_COLUMN_ICON           18
#define MGWEAPONS_COLUMN_DESCRIPTION    19

// "All the slots are taken"
#define TLK_STRREF_MG_SPECIALS_FULL     117547

// The step of the focus: the next or the previous control
#define FOCUS_STEP_NEXT                 2
#define FOCUS_STEP_PREVIOUS             -2

///////////////////////////////////////////////////////////////////////////////
//  CPanelMGSpecialSelect
//
//  The choice of the special weapons taken into a minigame.
///////////////////////////////////////////////////////////////////////////////

class CPanelMGSpecialSelect : public CGuiPanel
{
public:
    CPanelMGSpecialSelect(CGuiManager* pManager);
    virtual ~CPanelMGSpecialSelect();

    void SetMGData(int nMissionGroup, CExoString& sAreaTag, CExoString& sWaypoint, bool bUnused1, int nUnused2, bool bFromMenu);
    void LoadWeapons();
    void UpdateDescription();
    void EnableSelected(int nSlot, unsigned long nStrRef, CExoString sIcon, int nWeapon);
    BOOL ActiveIsSelected();

    void OnGo(CGuiControl* pControl, long nParam);
    void OnBackButton(CGuiControl* pControl, long nParam);
    void OnEnter(CGuiControl* pControl, long nParam);
    void OnAdd(CGuiControl* pControl, long nParam);
    void OnRemove(CGuiControl* pControl, long nParam);
    void OnMoveItem(CGuiControl* pControl, long nParam);
    void OnChangeFocus(CGuiControl* pControl, long nParam);
    void OnChangeFocusSelected(CGuiControl* pControl, long nParam);
    void OnExit(CGuiControl* pControl, long nParam);
    void OnListDown(CGuiControl* pControl, long nParam);
    void OnListUp(CGuiControl* pControl, long nParam);
    void OnMouseMove(CGuiControl* pControl, long nParam);
    void OnRStickDown(CGuiControl* pControl, long nParam);
    void OnRStickUp(CGuiControl* pControl, long nParam);
    void UpdateNextButton();

    // The buttons, labels and lists of the panel; the first button has no
    // control in the layout file

    CGuiButton m_btnReserved212;            // +212, not in the layout
    CGuiButton m_btnBack;                   // +920
    CGuiButton m_btnStart;                  // +1628
    CGuiLabel m_lblSelected;                // +2336
    CGuiLabel m_lblAvailable;               // +2832
    CGuiListBox m_lbAvailable;              // +3328
    CGuiLabel m_lblTitle;                   // +4684
    CGuiLabel m_lblDescription;             // +5180
    CGuiListBox m_lbDescription;            // +5676
    CGuiIconTextButton m_btnSpecial[MG_SPECIAL_SLOTS];      // +7032
    BOOL m_bSlotUsed[MG_SPECIAL_SLOTS];      // +10932
    int m_nNextSlot;                        // +10944, -1 when every slot is used
    CExoArrayList<CGuiControl*> m_lWeapons; // +10948
    C2DA* m_pWeapons2DA;                    // +10960
    int m_nMissionGroup;                    // +10964
    CExoString m_sAreaTag;                  // +10968
    CExoString m_sWaypoint;                 // +10980
    bool m_bReserved10992;                  // +10992, handed on to the campaign
    int m_nReserved10996;                   // +10996, handed on to the campaign
    bool m_bFromMenu;                       // +11000
};

#endif

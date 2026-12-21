#ifndef _CPANELMINIGAME_H_
#define _CPANELMINIGAME_H_

#include "cgui.h"
#include "cguicontrol.h"

class CManagerWarriors;

///////////////////////////////////////////////////////////////////////////////
//  cpanelminigame.h
//
//  The page of the main menu that starts a flying mission already unlocked.
///////////////////////////////////////////////////////////////////////////////

// One row of mggroups.2da
struct CMGMission
{
    int m_nMissionGroup;                    // +0
    int m_nTitleStrRef;                     // +4
    int m_nDescStrRef;                      // +8
    int m_nGroup;                           // +12, what unlocks it
    int m_nGUISlot;                         // +16
};

class CPanelMinigame : public CGuiPanel
{
public:
    CPanelMinigame(CManagerWarriors* pManager);
    virtual ~CPanelMinigame();

    void OnBackButton(CGuiControl* pControl, long nParam);
    void OnListUp(CGuiControl* pControl, long nParam);
    void OnListDown(CGuiControl* pControl, long nParam);
    void OnPageUp(CGuiControl* pControl, long nParam);
    void OnPageDown(CGuiControl* pControl, long nParam);
    void OnRStickUp(CGuiControl* pControl, long nParam);
    void OnRStickDown(CGuiControl* pControl, long nParam);
    void OnEnter(CGuiControl* pControl, long nParam);
    void OnExit(CGuiControl* pControl, long nParam);
    void OnSelectButton(CGuiControl* pControl, long nParam);
    void OnChangeItem(CGuiControl* pControl, long nParam);
    void LoadMGGroupData();
    static int CompMission(const void* pFirst, const void* pSecond);

    CGuiButton m_btnBack;                   // +212
    CGuiButton m_btnSelect;                 // +920
    CGuiLabel m_lblTitle;                   // +1628
    CGuiListBox m_lbMinigames;              // +2124
    CGuiLabel m_lblDesc;                    // +3480
    CGuiListBox m_lbDesc;                   // +3976
    CGuiListBox m_lbScore;                  // +5332
    CGuiLabel m_lblHeading;                 // +6688
    CGuiLabel m_lblHigh;                    // +7184
    CMGMission* m_pMissions;                // +7680
    int m_nMissions;                        // +7684
};

#endif

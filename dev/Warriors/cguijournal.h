#ifndef _CGUIJOURNAL_H_
#define _CGUIJOURNAL_H_

#include "cgui.h"
#include "autorimloader.h"

class CManagerWarriors;
class CJournal;

// The quests the journal lists
#define JOURNAL_FILTER_ACTIVE       0
#define JOURNAL_FILTER_SIDE         1
#define JOURNAL_FILTER_MAIN         2
#define JOURNAL_FILTER_COMPLETE     3
#define JOURNAL_NUM_FILTERS         4

// The buttons of the journal, as the left and right move through them
#define JOURNAL_BUTTON_FILTER       2
#define JOURNAL_BUTTON_REVIEW       3
#define JOURNAL_BUTTON_PLOT         4
#define JOURNAL_BUTTON_EXIT         5

///////////////////////////////////////////////////////////////////////////////
//  CGuiJournal
//  The journal: the quests of the player and the tasks of the selected quest
//  (10840 bytes).
///////////////////////////////////////////////////////////////////////////////

class CGuiJournal : public CGuiPanel
{
public:
    static const unsigned long m_aStrRefTopLabel[2];
    static const unsigned long m_aStrRefBottomLabel[2];

    CGuiJournal(CManagerWarriors* pManager);
    virtual ~CGuiJournal();
    virtual void Update(float fElapsed);
    virtual void OnPanelAdded();

    void OnEnter(CGuiControl* pControl, long nParam);
    void OnExit(CGuiControl* pControl, long nParam);
    void OnPageUp(CGuiControl* pControl, long nParam);
    void OnPageDown(CGuiControl* pControl, long nParam);
    void OnMessageButton(CGuiControl* pControl, long nParam);
    void OnPlotButton(CGuiControl* pControl, long nParam);
    void OnRStickUp(CGuiControl* pControl, long nParam);
    void OnRStickDown(CGuiControl* pControl, long nParam);
    void OnListUp(CGuiControl* pControl, long nParam);
    void OnListDown(CGuiControl* pControl, long nParam);
    void OnLeftRightButton(CGuiControl* pControl, long nParam);
    void OnMouseMove(CGuiControl* pControl, long nParam);
    void OnTaskSelect(CGuiControl* pControl, long nParam);
    void OnQuestSelect(CGuiControl* pControl, long nParam);
    void OnFilterChange(CGuiControl* pControl, long nParam);
    void SetText(CExoString sText);
    void FlagCurrentQuestAsViewed();
    void LoadJournal();
    void SelectFilterButton();
    void OnBackButton(CGuiControl* pControl, long nParam);
    void OnSort(CGuiControl* pControl, long nParam);
    void SetLastBottomButton();
    void SortUpdatedControlsToTop(CExoArrayList<CGuiControl*>&);

    CGuiButton m_btnFilter;                 // +212
    CGuiButton m_btnReview;                 // +920
    CGuiButton m_btnPlot;                   // +1628
    CGuiButton m_btnExit;                   // +2336
    CGuiButton m_btnUnused3044;             // +3044, never loaded
    int m_nActiveButton;                    // +3752
    CGuiListBox m_lbQuests;                 // +3756
    CGuiListBox m_lbTasks;                  // +5112
    CGuiLabel m_lblUnused6468;              // +6468, never loaded
    CGuiLabel m_lblUnused6964;              // +6964, never loaded
    CGuiLabel m_lblFilter;                  // +7460
    CGuiListBox m_lbDesc;                   // +7956
    CGuiLabel m_lblDescription;             // +9312
    CJournal* m_pJournal;                   // +9808
    int m_nSelectedTask;                    // +9812
    int m_nFilter;                          // +9816
    CGuiLabel m_lblLegend;                  // +9820
    CGuiLabel m_lblJournal;                 // +10316
    unsigned char m_nGender;                // +10812
    CExoArrayList<int> m_lViewedQuests;     // +10816
    CAutoFullscreenGuiRimLoader m_cRimLoader; // +10828
    BOOL m_bTasksChanged;                    // +10832
    BOOL m_bLoaded;                          // +10836
};

#endif

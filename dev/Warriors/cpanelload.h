#ifndef _CPANELLOAD_H_
#define _CPANELLOAD_H_

#include "cgui.h"
#include "cguicontrol.h"

class CManagerWarriors;


///////////////////////////////////////////////////////////////////////////////
//  CGuiFilenameButton
//
//  A saved game in the lists of the load and save panels (1240 bytes).
///////////////////////////////////////////////////////////////////////////////

class CGuiFilenameButton : public CGuiButton
{
public:
    wchar_t m_sFileName[MAX_PATH];          // +708, the directory of the save
    CExoString m_sSaveName;                 // +1228
};

///////////////////////////////////////////////////////////////////////////////
//  CPanelLoad
//
//  The load game panel.
///////////////////////////////////////////////////////////////////////////////

class CPanelLoad : public CGuiPanel
{
public:
    CPanelLoad(CManagerWarriors* pManager);
    virtual void Update(float fElapsed);

    void OnEnter(CGuiControl* pControl, long nParam);
    void OnExit(CGuiControl* pControl, long nParam);
    void OnPageUp(CGuiControl* pControl, long nParam);
    void OnPageDown(CGuiControl* pControl, long nParam);
    void OnListUp(CGuiControl* pControl, long nParam);
    void OnListDown(CGuiControl* pControl, long nParam);
    void OnBackButton(CGuiControl* pControl, long nParam);
    void OnEnterButton(CGuiControl* pControl, long nParam);
    void OnLoadGameConfirmation(CGuiControl* pControl, long nParam);
    void OnMasterButton(CGuiControl* pControl, long nParam);
    void OnSelectButton(CGuiControl* pControl, long nParam);
    void OnSortButton(CGuiControl* pControl, long nParam);
    void OnDeleteGameConfirmation(CGuiControl* pControl, long nParam);
    void OnDeleteButton(CGuiControl* pControl, long nParam);
    void SetPanelMode();
    void LoadGames(CGuiListBox* pListBox, int nReserved);
    static void DisplayErrorMessage(unsigned int nError, const CExoString& sSaveName);
    void LoadGamesFake(CGuiListBox*);
    void OnErrorMessageConfirmation(CGuiControl* pControl, long nParam);
    void OnPlotButton(CGuiControl* pControl, long nParam);

    CGuiListBox m_lbGames;                  // +212
    CGuiListBox m_lbPlots;                  // +1568
    CGuiLabel m_lblReserved2924;            // +2924, never loaded
    CGuiLabel m_lblReserved3420;            // +3420, never loaded
    CGuiLabel m_lblTitle;                   // +3916
    CGuiLabel m_lblReserved4412;            // +4412, never loaded
    CGuiLabel m_lblReserved4908;            // +4908, never loaded
    // PC 0x0055BBC0
    void ClearPicture()
    {
        m_lblPicture.m_cBorder.m_cParams.SetFillImage("", 0);
    }

    CGuiLabel m_lblPicture;                 // +5404
    CGuiButton m_btnReverse;                // +5900
    BOOL m_bSortAscending;                   // +6608
    CGuiButton m_btnLoad;                   // +6612
    CGuiButton m_btnBack;                   // +7320
    CGuiButton m_btnDelete;                 // +8028
    CGuiButton m_btnMaster;                 // +8736
    CGuiLabel m_lblNoGames;                 // +9444
    CGuiLabel m_lblLegend;                  // +9940
    CGuiLabel m_lblMain;                    // +10436
    void SetInGame(bool bInGame) { m_bInGame = bInGame; }
    void SetBackPanel(int nBackPanel) { m_nBackPanel = nBackPanel; }

    CExoString m_sSaveName;                 // +10932
    CExoString m_sDisplayName;              // +10944
    const wchar_t* m_sFileName;             // +10956
    bool m_bInGame;                         // +10960, cleared when opened from the main menu
    bool m_bPlotMode;                       // +10961, the list of the plots is shown
    int m_nBackPanel;                       // +10964
    float m_fPictureDelay;                  // +10968
    bool m_bJadeMaster;                     // +10972
};

///////////////////////////////////////////////////////////////////////////////
//  CPanelSave
//
//  The save game panel.
///////////////////////////////////////////////////////////////////////////////

class CPanelSave : public CGuiPanel
{
public:
    static const int MAXSAVESLOTS;
    static const int MAXAUTOSAVESLOTS;

    CPanelSave(CManagerWarriors* pManager);
    virtual ~CPanelSave();

    void OnEnter(CGuiControl* pControl, long nParam);
    void OnExit(CGuiControl* pControl, long nParam);
    void OnPageUp(CGuiControl* pControl, long nParam);
    void OnPageDown(CGuiControl* pControl, long nParam);
    void OnListUp(CGuiControl* pControl, long nParam);
    void OnListDown(CGuiControl* pControl, long nParam);
    void OnLeft(CGuiControl* pControl, long nParam);
    void OnRight(CGuiControl* pControl, long nParam);
    void OnConfirmation(CGuiControl* pControl, long nParam);
    void OnNoConfirmation(CGuiControl* pControl, long nParam);
    void OnSaveGameConfirmation(CGuiControl* pControl, long nParam);
    void OnSelectButton(CGuiControl* pControl, long nParam);
    void OnDeleteGameConfirmation(CGuiControl* pControl, long nParam);
    void OnSortButton(CGuiControl* pControl, long nParam);
    void OnEnterButton(CGuiControl* pControl, long nParam);
    void OnDeleteButton(CGuiControl* pControl, long nParam);
    void OnBackButton(CGuiControl* pControl, long nParam);
    void CreateNewSaveName();
    void LoadGames(CGuiListBox* pListBox);
    static int ValidateFile(const CExoString& sFileName, BOOL bWriteImage);
    static short CompareSaveGames(CGuiFilenameButton* pFirst, CGuiFilenameButton* pSecond);
    static BOOL GetSaveGameTime(CGuiFilenameButton* pButton, FILETIME& cTime);
    void LoadGamesFake(CGuiListBox*);
    void OnDiskFullConfirm(CGuiControl* pControl, long nParam);
    void OnErrorMessageConfirmation(CGuiControl* pControl, long nParam);
    static void SortGames(CExoArrayList<CGuiControl*>& lSaves, BOOL bSkipFirst, BOOL bAscending);

    CGuiButton m_btnSave;                   // +212
    CGuiButton m_btnDelete;                 // +920
    CGuiButton m_btnReverse;                // +1628
    CGuiButton m_btnReturn;                 // +2336
    CGuiListBox m_lbGames;                  // +3044
    CGuiLabel m_lblReserved4400;            // +4400, never loaded
    CGuiLabel m_lblFeedback;                // +4896
    // PC 0x0055BBF0
    void ClearPicture()
    {
        m_lblPicture.m_cBorder.m_cParams.SetFillImage("", 0);
    }

    CGuiLabel m_lblPicture;                 // +5392
    CGuiLabel m_lblLegend;                  // +5888
    CGuiLabel m_lblSave;                    // +6384
    CExoString m_sOldSaveName;              // +6880
    const wchar_t* m_sFileName;             // +6892
    CExoString m_sNewSaveName;              // +6896
    BOOL m_bSortAscending;                   // +6908
    BOOL m_bWarnFull;                        // +6912
};

#endif

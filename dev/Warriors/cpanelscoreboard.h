#ifndef _CPANELSCOREBOARD_H_
#define _CPANELSCOREBOARD_H_

#include "exobase.h"
#include "cgui.h"
#include "cguicontrol.h"

#include "cguimanager.h"

///////////////////////////////////////////////////////////////////////////////
//  CScoreEntry
//
//  One name and score of a score board (24 bytes).
///////////////////////////////////////////////////////////////////////////////

class CScoreEntry
{
public:
    CExoLocString m_sName;                  // +0
    int m_nScore;                           // +20
};

///////////////////////////////////////////////////////////////////////////////
//  CScoreList
//
//  The entries of a score board, kept in a file (16 bytes).
///////////////////////////////////////////////////////////////////////////////

class CScoreList
{
public:
    BOOL Load(const CResRef& cResRef, BOOL bAscending);
    BOOL Save(const CResRef& cResRef);
    void Clear();
    int GetPosition(int nScore);

    CExoArrayList<CScoreEntry*> m_lEntries; // +0
    BOOL m_bAscending;                       // +12
};

///////////////////////////////////////////////////////////////////////////////
//  CPanelScoreBoard
//
//  The panel that shows one score board (3696 bytes).
///////////////////////////////////////////////////////////////////////////////

class CPanelScoreBoard : public CGuiPanel
{
public:
    CPanelScoreBoard(CManagerWarriors* pManager, int nBoard);

    void OnBackButton(CGuiControl* pControl, long nParam);
    void OnActionButton(CGuiControl* pControl, long nParam);
    void OnControlSelect(CGuiControl* pControl, long nParam);

    CGuiLabel m_lblTitle;                   // +212
    CGuiLabel m_lblName;                    // +708
    CGuiLabel m_lblScore;                   // +1204
    CGuiLabel m_lblProtoIcon;               // +1700
    CGuiLabel m_lblProtoName;               // +2196
    CGuiLabel m_lblProtoScore;              // +2692
    CGuiLabel* m_plblIcons;                 // +3188, one of each for an entry
    CGuiLabel* m_plblNames;                 // +3192
    CGuiLabel* m_plblScores;                // +3196
    CGuiLabel m_lblLegend;                  // +3200
};

///////////////////////////////////////////////////////////////////////////////
//  Inline functions of the manager
///////////////////////////////////////////////////////////////////////////////

// PC 0x0047A350
inline void CManagerWarriors::ShowScoreBoard(int nBoard)
{
    m_pScoreBoard = new CPanelScoreBoard(this, nBoard);
    AddPanel(m_pScoreBoard, GUI_PANEL_FLAG_PUSH_MODAL, TRUE);
    m_pScoreBoard->SetWantsInput(TRUE);
}

#endif

#ifndef _CPANELAREASELECT_H_
#define _CPANELAREASELECT_H_

///////////////////////////////////////////////////////////////////////////////
//  cpanelareaselect.h
//
//  The areas of a place on the world map that has more than one.
///////////////////////////////////////////////////////////////////////////////

#include "cgui.h"
#include "cguicontrol.h"

class CManagerWarriors;

class CPanelAreaSelect : public CGuiPanel
{
public:
    CPanelAreaSelect(CManagerWarriors* pManager);
    virtual ~CPanelAreaSelect();

    void OnA(CGuiControl* pControl, long nParam);
    void OnB(CGuiControl* pControl, long nParam);
    void AddArea(int, int, CResRef);
    void ClosePanel();
    void OnEnter(CGuiControl* pControl, long nParam);
    void RefreshList();
    void SetDefaultArea(int nDefaultArea);

    CGuiLabel m_lblTitle;                   // +212
    CGuiListBox m_lbAreas;                  // +708
    CGuiLabel m_lblBtnA;                    // +2064
    CGuiLabel m_lblBtnAText;                // +2560
    CGuiLabel m_lblBtnB;                    // +3056
    CGuiLabel m_lblBtnBText;                // +3552
    CExoArrayList<CGuiControl*> m_lItems;   // +4048
    int m_nPreviousArea;                    // +4060
};

#endif

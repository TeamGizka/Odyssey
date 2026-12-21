///////////////////////////////////////////////////////////////////////////////
//  cpanelareaselect.cpp
//
//  The areas of a place on the world map that has more than one.
///////////////////////////////////////////////////////////////////////////////

#include "exobase.h"
#include "cguimanager.h"
#include "cpanelareaselect.h"
#include "cworldmap.h"

// PC 0x00537A90
CPanelAreaSelect::~CPanelAreaSelect()
{
    int nNumItems = m_lItems.num;
    for (int i = 0; i < nNumItems; i++)
    {
        delete m_lItems[i];
        m_lItems[i] = NULL;
    }
}

// PC 0x00537CA0
void CPanelAreaSelect::OnA(CGuiControl* pControl, long nParam)
{
    m_pManager->AsWarriorsManager()->DeletePanel(PANEL_AREA_SELECT);
}

// PC 0x00537CC0
void CPanelAreaSelect::OnB(CGuiControl* pControl, long nParam)
{
    CManagerWarriors* pManager = m_pManager->AsWarriorsManager();
    CPanelWorldMap* pWorldMap = (CPanelWorldMap*)pManager->GetPanel(PANEL_WORLD_MAP);
    pWorldMap->SetCurrentArea(m_nPreviousArea);
    m_pManager->AsWarriorsManager()->DeletePanel(PANEL_AREA_SELECT);
}

// PC 0x00537D00
CPanelAreaSelect::CPanelAreaSelect(CManagerWarriors* pManager)
    : CGuiPanel(pManager)
{
    m_nPreviousArea = -1;

    StartLoadFromLayout("selectarea");
    InitControl(m_lblTitle, "LabelTitle", TRUE);
    InitControl(m_lbAreas, "ListboxAreas", TRUE);
    InitControl(m_lblBtnA, "LabelBtnA", TRUE);
    InitControl(m_lblBtnAText, "LabelBtnAText", TRUE);
    InitControl(m_lblBtnB, "LabelBtnB", TRUE);
    InitControl(m_lblBtnBText, "LabelBtnBText", TRUE);
    StopLoadFromLayout();
    AddEvent(GUIEVENT_ACTIVATE, this, (PFNGUIEVENT)&CPanelAreaSelect::OnA);
    AddEvent(GUIEVENT_BACK, this, (PFNGUIEVENT)&CPanelAreaSelect::OnB);
    SetActiveControl(&m_lbAreas, FALSE);
}

///////////////////////////////////////////////////////////////////////////////
//  cpanelareaselect.cpp
//
//  The areas of a place on the world map that has more than one.
///////////////////////////////////////////////////////////////////////////////

#include "exobase.h"
#include "cguimanager.h"
#include "cpanelareaselect.h"
#include "cworldmap.h"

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
    pWorldMap->SetToArea(m_nPreviousArea);
    m_pManager->AsWarriorsManager()->DeletePanel(PANEL_AREA_SELECT);
}

void CPanelAreaSelect::AddArea(int nStrRef, int nArea, CResRef cAreaName)
{
    CGuiControl* pProto = m_lbAreas.GetProtoItem();
    CGuiExtent cItem = pProto->m_cExtent;
    CGuiLabelHilight* pItem = new CGuiLabelHilight;
    pItem->Initialize(cItem, (CGuiLabelHilight*)pProto);
    pItem->AddEvent(GUIEVENT_ACTIVE_ON, this, (PFNGUIEVENT)&CPanelAreaSelect::OnEnter);
    pItem->m_nID = nArea;
    pItem->m_cText.m_cParams.SetStrRef(nStrRef);
    m_lItems.Add(pItem);
}

void CPanelAreaSelect::OnEnter(CGuiControl* pControl, long nParam)
{
    if (pControl != NULL)
    {
        CPanelWorldMap* pWorldMap = (CPanelWorldMap*)m_pManager->AsWarriorsManager()->GetPanel(PANEL_WORLD_MAP);
        if (pWorldMap != NULL)
        {
            pWorldMap->SetToArea(pControl->m_nID);
        }
    }
}

void CPanelAreaSelect::RefreshList()
{
    m_lbAreas.AddControls(m_lItems, FALSE, FALSE, FALSE, TRUE);
}

void CPanelAreaSelect::SetDefaultArea(int nDefaultArea)
{
    int nItems = m_lItems.num;
    for (int i = 0; i < nItems; i++)
    {
        if (m_lItems[i]->m_nID == nDefaultArea)
        {
            m_lbAreas.SetSelectedControl(i, FALSE);
            m_nPreviousArea = i;
            return;
        }
    }
}

void CPanelAreaSelect::ClosePanel()
{
    m_pManager->AsWarriorsManager()->DeletePanel(PANEL_AREA_SELECT);
}

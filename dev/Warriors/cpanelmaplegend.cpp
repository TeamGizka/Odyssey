///////////////////////////////////////////////////////////////////////////////
//  cpanelmaplegend.cpp
//
//  The signs of the area map and what they stand for.
///////////////////////////////////////////////////////////////////////////////

#include "exobase.h"
#include "cpanelmaplegend.h"
#include "cappbase.h"
#include "cguimanager.h"
#include "crules.h"
#include "exo2da.h"

#define MAPPINS_COLUMN_ICON         1
#define MAPPINS_COLUMN_NAME         2

// PC 0x00567A30
CPanelMapLegend::CPanelMapLegend(CManagerWarriors* pManager)
    : CGuiPanel(pManager)
{
    StartLoadFromLayout("lti_maplegend");
    InitControl(m_lblTitle, "lTitle", TRUE);
    InitControl(m_btnBack, "ButtonBack", TRUE);
    m_btnBack.AddEvent(GUIEVENT_ACTIVATE, this, (PFNGUIEVENT)&CPanelMapLegend::OnBackButton);
    m_btnBack.AddEvent(GUIEVENT_SELECT, this, (PFNGUIEVENT)&CPanelMapLegend::OnBackButton);
    AddEvent(GUIEVENT_BACK, this, (PFNGUIEVENT)&CPanelMapLegend::OnBackButton);
    AddEvent(GUIEVENT_MOUSE_MIDDLE_DOWN, this, (PFNGUIEVENT)&CPanelMapLegend::OnBackButton);
    SetActiveControl(&m_btnBack, FALSE);
    InitControl(m_lblIcons[0], "lIcon0", TRUE);
    InitControl(m_lblIcons[1], "lIcon1", TRUE);
    InitControl(m_lblIcons[2], "lIcon2", TRUE);
    InitControl(m_lblIcons[3], "lIcon3", TRUE);
    InitControl(m_lblIcons[4], "lIcon4", TRUE);
    InitControl(m_lblIcons[5], "lIcon5", TRUE);
    InitControl(m_lblIcons[6], "lIcon6", TRUE);
    InitControl(m_lblNames[0], "lName0", TRUE);
    InitControl(m_lblNames[1], "lName1", TRUE);
    InitControl(m_lblNames[2], "lName2", TRUE);
    InitControl(m_lblNames[3], "lName3", TRUE);
    InitControl(m_lblNames[4], "lName4", TRUE);
    InitControl(m_lblNames[5], "lName5", TRUE);
    InitControl(m_lblNames[6], "lName6", TRUE);
    StopLoadFromLayout();

    C2DA* p2DA = g_pRules->Get2DArrays()->Get2DA(TWODA_MAPPINS);
    CExoString sIcon;
    for (int i = 0; i < NUM_MAP_LEGEND_ITEMS; i++)
    {
        if (!p2DA->GetCExoStringEntry(i, MAPPINS_COLUMN_ICON, &sIcon))
        {
            sIcon = "ui_mapnote";
        }
        m_lblIcons[i].m_cBorder.m_cParams.SetFillImage(sIcon, FALSE);
        int nStrRef;
        p2DA->GetINTEntry(i, MAPPINS_COLUMN_NAME, &nStrRef);
        m_lblNames[i].m_cText.m_cParams.SetStrRef(nStrRef);
    }
}

// PC 0x00567A00
void CPanelMapLegend::OnBackButton(CGuiControl* pControl, long nParam)
{
    if (nParam < -1 || nParam > 1 || nParam > 0)
    {
        g_pAppBase->GetGuiManager()->DeletePanel(PANEL_MAP_LEGEND);
    }
}

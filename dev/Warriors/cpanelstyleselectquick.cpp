// cpanelstyleselectquick.cpp: the quick change list of the style slots
#include "exobase.h"
#include "exo2da.h"
#include "../Aurora/aurora.h"
#include "cguimanager.h"
#include "cpanelstyleselectquick.h"
#include "cpanelpcstyles.h"
#include "cpanelcombatstyleselector.h"
#include "cappbase.h"
#include "ccampaign.h"
#include "cplayercreature.h"
#include "cstyledescriptor.h"
#include "cstyletreestorage.h"
#include "ccombat.h"
#include "crules.h"
#include "cwartlktable.h"

// PC 0x00589C30
CQuickChangeData::CQuickChangeData()
{
    m_nStyle = -1;
    m_nLevel = -1;
}

// PC 0x00589CF0
void CPanelStyleSelectQuick2::OnEnter(CGuiControl* pControl, long nParam)
{
    if (pControl != &m_btnCancel)
    {
        SetActiveControl(&m_lbStyles, FALSE);
        m_bResync = TRUE;
    }
}

// PC 0x00589D20
void CPanelStyleSelectQuick2::OnB(CGuiControl* pControl, long nParam)
{
    m_pManager->AsWarriorsManager()->DeletePanel(PANEL_STYLE_SELECT_QUICK);
}

// PC 0x00589D40
void CPanelStyleSelectQuick2::SetOriginExtent(CGuiExtent cExtent)
{
    CGuiExtent cNewExtent = m_cExtent;
    cNewExtent.m_nLeft = cExtent.m_nLeft - 2;
    cNewExtent.m_nTop = cExtent.m_nHeight - cNewExtent.m_nHeight + cExtent.m_nTop + 2;
    SetExtent(cNewExtent);
}

// PC 0x00589D90
void CPanelStyleSelectQuick2::SortData()
{
    int nNumData = m_lData.num;
    for (int nData = 0; nData < nNumData; nData++)
    {
        for (int nNext = nData + 1; nNext < nNumData; nNext++)
        {
            if (m_lData[nData]->m_sName > m_lData[nNext]->m_sName)
            {
                CQuickChangeData* pTemp = m_lData[nData];
                m_lData[nData] = m_lData[nNext];
                m_lData[nNext] = pTemp;
            }
        }
    }
}

// PC 0x00589F10
void CPanelStyleSelectQuick2::PurgeDataList()
{
    int nNumData = m_lData.num;
    for (int nData = 0; nData < nNumData; nData++)
    {
        delete m_lData[nData];
    }
    m_lData.num = 0;
}

// PC 0x00589F90
void CPanelStyleSelectQuick2::ResyncIcons()
{
    int nNumItems = m_lbStyles.GetNumItems();
    int nIcon = 0;
    for (int nItem = 0; nItem < nNumItems && nIcon < QUICKCHANGE_NUM_ICONS; nItem++)
    {
        CGuiControl* pControl = m_lbStyles.GetControl(nItem);
        if (pControl == NULL)
        {
            continue;
        }
        CGuiButton* pButton = pControl->AsButton();
        if (pButton == NULL)
        {
            continue;
        }
        CGuiExtent cExtent = pButton->m_cExtent;
        if (cExtent.m_nTop + cExtent.m_nHeight > 0)
        {
            m_lblIcons[nIcon].m_cBorder.m_cParams.SetFillImage(m_lData[pButton->m_nUserData]->m_sIcon, 0);
            CExoString sLevel;
            if (m_lData[nItem]->m_nLevel >= 0)
            {
                sLevel = m_lData[nItem]->m_nLevel - 1;
            }
            m_lblLevels[nIcon].m_cText.m_cParams.SetText(sLevel);
            nIcon++;
        }
    }
}

// PC 0x0058A140
void CPanelStyleSelectQuick2::OnA(CGuiControl* pControl, long nParam)
{
    m_pManager->AsWarriorsManager()->DeletePanel(PANEL_STYLE_SELECT_QUICK);
    CGuiControl* pSelected = m_lbStyles.GetSelectedControl();
    if (pSelected != NULL)
    {
        int nData = pSelected->m_nUserData;
        int nStyle = m_lData[nData]->m_nStyle;
        CPlayerCreature* pPlayer = g_pAppBase->m_pCampaign->GetPlayerCreature();
        pPlayer->m_cStyleMapping.m_anStyle[m_nSlot] = nStyle;
        if (m_pManager->AsWarriorsManager()->m_pPanel108 != NULL)
        {
            ((CPanelCombatStyleSelector1*)m_pManager->AsWarriorsManager()->m_pPanel108)->SetupIcons(FALSE);
            int nCurrent = nData > 0 ? m_lData[nData]->m_nStyle : pPlayer->GetCurrentStyle();
            if (pPlayer->m_nCombatState)
            {
                ((CPanelCombatStyleSelector1*)m_pManager->AsWarriorsManager()->m_pPanel108)->PerformAction((unsigned char)m_nSlot, TRUE);
            }
            else
            {
                pPlayer->m_cStyleMapping.m_nCurrentSlot = nCurrent;
            }
        }
    }
}

// PC 0x0058A240
void CPanelStyleSelectQuick2::Draw(float fElapsed)
{
    if (m_bResync)
    {
        m_bResync = FALSE;
        ResyncIcons();
        AurMakeCurrent();
    }
    CGuiPanel::Draw(fElapsed);
}

// PC 0x0058A270
BOOL CPanelStyleSelectQuick2::SetCurrentStyleID(int nStyle)
{
    int nNumItems = m_lbStyles.GetNumItems();
    for (int nItem = 0; nItem < nNumItems; nItem++)
    {
        CGuiControl* pControl = m_lbStyles.GetControl(nItem);
        if (pControl != NULL && m_lData[pControl->m_nUserData]->m_nStyle == nStyle)
        {
            m_lbStyles.SetActiveControl(pControl, FALSE);
        }
    }
    return TRUE;
}

// PC 0x0058A310
void CPanelStyleSelectQuick2::OnUp(CGuiControl* pControl, long nParam)
{
    if (nParam == 1)
    {
        m_bPassInputToControl = FALSE;
        if (m_pActiveControl == &m_btnCancel)
        {
            m_lbStyles.SetSelectedControl(m_lbStyles.GetNumItems() - 1, FALSE);
            SetActiveControl(&m_lbStyles, FALSE);
        }
        else if (m_lbStyles.m_nSelectedItem == 0)
        {
            SetActiveControl(&m_btnCancel, FALSE);
        }
        else
        {
            m_bPassInputToControl = TRUE;
        }
    }
}

// PC 0x0058A380
void CPanelStyleSelectQuick2::OnDown(CGuiControl* pControl, long nParam)
{
    if (nParam == -1)
    {
        m_bPassInputToControl = FALSE;
        if (m_pActiveControl == &m_btnCancel)
        {
            m_lbStyles.SetSelectedControl(0, FALSE);
            SetActiveControl(&m_lbStyles, FALSE);
        }
        else if (m_lbStyles.m_nSelectedItem == m_lbStyles.GetNumItems() - 1)
        {
            SetActiveControl(&m_btnCancel, FALSE);
        }
        else
        {
            m_bPassInputToControl = TRUE;
        }
    }
}

// PC 0x0058A3F0
CPanelStyleSelectQuick2::~CPanelStyleSelectQuick2()
{
    PurgeDataList();
    CPanelCombatStyleSelector1* pSelector = (CPanelCombatStyleSelector1*)m_pManager->AsWarriorsManager()->m_pPanel108;
    if (pSelector != NULL)
    {
        pSelector->ShowStyleName(TRUE);
        if (m_bFaded)
        {
            pSelector->m_cEventScheduler.AddEventFade(1.0f, 0.0f, 0.05f, 0.5f, 5.0f, GUI_EVENT_TYPE_REPLACE);
        }
    }
}

// PC 0x0058A520
void CPanelStyleSelectQuick2::LoadListBox()
{
    m_lbStyles.ClearItems();
    int nNumData = m_lData.num;
    CExoArrayList<CGuiControl*> lControls;
    lControls.SetSize(nNumData);
    CGuiControl* pProto = m_lbStyles.m_pProtoItem;
    CGuiExtent cExtent = pProto->m_cExtent;
    for (int nData = 0; nData < nNumData; nData++)
    {
        CGuiButton* pButton = new CGuiButton;
        pButton->Initialize(cExtent, (CGuiButton*)pProto);
        lControls[nData] = pButton;
        pButton->m_cText.m_cParams.SetText(m_lData[nData]->m_sName);
        pButton->AddEvent(GUIEVENT_ACTIVE_ON, this, (PFNGUIEVENT)&CPanelStyleSelectQuick2::OnEnter);
        pButton->AddEvent(GUIEVENT_ACTIVATE, this, (PFNGUIEVENT)&CPanelStyleSelectQuick2::OnA);
        pButton->AddEvent(GUIEVENT_SELECT, this, (PFNGUIEVENT)&CPanelStyleSelectQuick2::OnA);
        pButton->m_nUserData = nData;
    }
    m_lbStyles.AddControls(lControls, TRUE, FALSE, FALSE, TRUE);
}

// PC 0x0058A6D0
void CPanelStyleSelectQuick2::InitData()
{
    CPlayerCreature* pPlayer = g_pAppBase->m_pCampaign->GetPlayerCreature();
    if (pPlayer != NULL)
    {
        PurgeDataList();
        int nNumStyles = pPlayer->m_lStyles.num;
        C2DA* pStyleTypes = g_pRules->m_p2DArrays->Get2DA(TWODA_STYLETYPES);
        for (int nStyle = 0; nStyle < nNumStyles; nStyle++)
        {
            if (pPlayer->m_lStyles[nStyle]->IsValid() && pPlayer->m_lStyles[nStyle]->m_nReserved140 <= 0)
            {
                int nStyleId = pPlayer->m_lStyles[nStyle]->m_nStyle;
                CStyleGroup* pGroup = g_pAppBase->m_pCombat->GetStyleGroup(nStyleId);
                int bDisplay;
                if (pGroup != NULL && pStyleTypes->GetINTEntry(pGroup->m_nType, STYLETYPES_COLUMN_DISPLAY, &bDisplay) && bDisplay)
                {
                    CQuickChangeData* pData = new CQuickChangeData;
                    pData->m_nStyle = nStyleId;
                    CStyleDescriptor* pStyle = pPlayer->m_lStyles[nStyle];
                    pData->m_sName = g_pAppBase->m_pTlkTable->GetSimpleString(pStyle->m_nReserved120, TRUE, 0);
                    pData->m_sIcon = pStyle->m_sReserved128;
                    pData->m_nLevel = pStyle->m_nLevel;
                    m_lData.Add(pData);
                }
            }
        }
        SortData();
    }
}

// PC 0x0058A900
CPanelStyleSelectQuick2::CPanelStyleSelectQuick2(CManagerWarriors* pManager)
    : CGuiPanel(pManager)
{
    m_bResync = FALSE;
    m_nSlot = 0;
    StartLoadFromLayout("lti_stylequick");
    InitControl(m_lblTitle, "LabelTitle", TRUE);
    InitControl(m_lbStyles, "ListBoxStyles", TRUE);
    InitControl(m_btnCancel, "ButtonCancel", TRUE);
    InitControl(m_lblIcons[0], "LabelIcon1", TRUE);
    InitControl(m_lblIcons[1], "LabelIcon2", TRUE);
    InitControl(m_lblIcons[2], "LabelIcon3", TRUE);
    InitControl(m_lblIcons[3], "LabelIcon4", TRUE);
    InitControl(m_lblLevels[0], "LabelLevel1", TRUE);
    InitControl(m_lblLevels[1], "LabelLevel2", TRUE);
    InitControl(m_lblLevels[2], "LabelLevel3", TRUE);
    InitControl(m_lblLevels[3], "LabelLevel4", TRUE);
    m_btnCancel.AddEvent(GUIEVENT_ACTIVATE, this, (PFNGUIEVENT)&CPanelStyleSelectQuick2::OnB);
    m_btnCancel.AddEvent(GUIEVENT_SELECT, this, (PFNGUIEVENT)&CPanelStyleSelectQuick2::OnB);
    m_btnCancel.AddEvent(GUIEVENT_ACTIVE_ON, this, (PFNGUIEVENT)&CPanelStyleSelectQuick2::OnEnter);
    AddEvent(GUIEVENT_UP, this, (PFNGUIEVENT)&CPanelStyleSelectQuick2::OnUp);
    AddEvent(GUIEVENT_DOWN, this, (PFNGUIEVENT)&CPanelStyleSelectQuick2::OnDown);
    AddEvent(GUIEVENT_BACK, this, (PFNGUIEVENT)&CPanelStyleSelectQuick2::OnB);
    m_lbStyles.m_bActivateSelection = FALSE;
    StopLoadFromLayout();
    InitData();
    LoadListBox();
    SetActiveControl(&m_lbStyles, FALSE);
    CPanelCombatStyleSelector1* pSelector = (CPanelCombatStyleSelector1*)m_pManager->AsWarriorsManager()->m_pPanel108;
    if (pSelector != NULL)
    {
        pSelector->ShowStyleName(FALSE);
        if (pSelector->m_cEventScheduler.GetNumPendingEvents() > 0)
        {
            m_bFaded = TRUE;
            pSelector->m_cEventScheduler.AddEventFade(0.0f, 1.0f, 1.0f, 0.0f, 0.0f, GUI_EVENT_TYPE_REPLACE);
        }
        else
        {
            m_bFaded = FALSE;
        }
    }
    else
    {
        m_bFaded = FALSE;
    }
    CGuiManager::m_MouseInfo.ShowMouseCursor();
}

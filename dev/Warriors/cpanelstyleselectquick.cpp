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

// The time an icon or the background takes to its new place
#define QUICKSELECT_MOVE_TIME       0.25f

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
    m_lbStyles.SetActivateSelection(FALSE);
    StopLoadFromLayout();
    InitData();
    LoadListBox();
    SetActiveControl(&m_lbStyles, FALSE);
    CPanelCombatStyleSelector1* pSelector = m_pManager->AsWarriorsManager()->GetCombatStyleSelector();
    if (pSelector != NULL)
    {
        pSelector->ShowStyleName(FALSE);
    }
    if (pSelector != NULL && pSelector->m_cEventScheduler.GetNumPendingEvents() > 0)
    {
        m_bFaded = TRUE;
        pSelector->m_cEventScheduler.AddEventFade(0.0f, 1.0f, 1.0f, 0.0f, 0.0f, GUI_EVENT_TYPE_REPLACE);
    }
    else
    {
        m_bFaded = FALSE;
    }
    CGuiManager::m_MouseInfo.ShowMouseCursor();
}

CPanelStyleSelectQuick::CPanelStyleSelectQuick(CManagerWarriors* pManager)
    : CGuiPanel(pManager)
{
    m_nCenter = -1;
    StartLoadFromLayout("stylequick");
    InitControl(m_lblStyleName, "LabelStyleName", TRUE);
    InitControl(m_lblSelect, "LabelSelect", TRUE);
    InitControl(m_lblBackground, "LabelBackground", TRUE);
    InitControl(m_lblTitle, "LabelTitle", TRUE);
    InitControl(m_lblStyles[0], "LabelStyle1", TRUE);
    InitControl(m_lblStyles[1], "LabelStyle2", TRUE);
    InitControl(m_lblStyles[2], "LabelStyle3", TRUE);
    InitControl(m_lblStyles[3], "LabelStyle4", TRUE);
    InitControl(m_lblStyles[4], "LabelStyle5", TRUE);
    InitControl(m_lblStyles[5], "LabelStyle6", TRUE);
    InitControl(m_lblStyles[6], "LabelStyle7", TRUE);
    AddEvent(GUIEVENT_ACTIVATE, this, (PFNGUIEVENT)&CPanelStyleSelectQuick::OnA);
    AddEvent(GUIEVENT_BACK, this, (PFNGUIEVENT)&CPanelStyleSelectQuick::OnB);
    AddEvent(GUIEVENT_LEFT, this, (PFNGUIEVENT)&CPanelStyleSelectQuick::OnLeft);
    AddEvent(GUIEVENT_RIGHT, this, (PFNGUIEVENT)&CPanelStyleSelectQuick::OnRight);
    StopLoadFromLayout();
    for (int nIcon = 0; nIcon < QUICKSELECT_NUM_ICONS; nIcon++)
    {
        m_cStyleExtents[nIcon] = m_lblStyles[nIcon].m_cExtent;
    }
    m_cOriginExtent = m_lblBackground.m_cExtent;
    m_cBackgroundExtent = m_lblBackground.m_cExtent;
    InitData();
}

void CPanelStyleSelectQuick::OnA(CGuiControl* pControl, long nParam)
{
    m_pManager->AsWarriorsManager()->DeletePanel(PANEL_STYLE_SELECT_QUICK);
    int nStyle = m_lData[m_nCenter]->m_nStyle;
    CPlayerCreature* pPlayer = g_pAppBase->GetCampaign()->GetPlayerCreature();
    for (int nSlot = 0; nSlot < STYLEMAPPING_NUM_SLOTS; nSlot++)
    {
        if (pPlayer->m_cStyleMapping.m_anStyle[nSlot] == nStyle)
        {
            pPlayer->m_cStyleMapping.m_anStyle[nSlot] = -1;
        }
    }
    pPlayer->m_cStyleMapping.m_anStyle[m_nSlot] = nStyle;
    if (m_pManager->AsWarriorsManager()->GetCombatStyleSelector() != NULL)
    {
        m_pManager->AsWarriorsManager()->GetCombatStyleSelector()->SetupIcons(TRUE);
        pPlayer->StartStyleSwitch(m_lData[m_nCenter]->m_nStyle, FALSE, TRUE);
    }
}

void CPanelStyleSelectQuick::OnB(CGuiControl* pControl, long nParam)
{
    m_pManager->AsWarriorsManager()->DeletePanel(PANEL_STYLE_SELECT_QUICK);
}

void CPanelStyleSelectQuick::OnLeft(CGuiControl* pControl, long nParam)
{
    if (nParam == -1)
    {
        ScrollOnePosition(FALSE, TRUE);
    }
}

void CPanelStyleSelectQuick::OnRight(CGuiControl* pControl, long nParam)
{
    if (nParam == 1)
    {
        ScrollOnePosition(TRUE, TRUE);
    }
}

void CPanelStyleSelectQuick::InitData()
{
    CPlayerCreature* pPlayer = g_pAppBase->GetCampaign()->GetPlayerCreature();
    if (pPlayer != NULL)
    {
        PurgeDataList();
        int nNumStyles = pPlayer->GetStyleList().num;
        int nNumData = 0;
        for (int nStyle = 0; nStyle <= nNumStyles; nStyle++)
        {
            CStyleDescriptor* pStyle = pPlayer->m_lStyles[pPlayer->GetStyleIndexOfStyleID(pPlayer->m_lStyles[nStyle]->m_nStyle)];
            if (pStyle != NULL && pStyle->m_nStyle < 0)
            {
                continue;
            }
            m_lData.Add(new CQuickChangeData);
            nNumData++;
            m_lData[nNumData]->m_nStyle = pPlayer->m_lStyles[nStyle]->m_nStyle;
            m_lData[nNumData]->m_sName = g_pAppBase->GetTlkTable()->GetSimpleString(pStyle->m_nNameStrRef, TRUE, 0);
            m_lData[nNumData]->m_sIcon = pStyle->m_sIcon;
            AddControl(&m_lData[nNumData]->m_lblReserved32);
            m_lData[nNumData]->m_lblReserved32.m_bVisible = FALSE;
            m_lData[nNumData]->m_lblReserved32.m_cBorder.m_cParams.SetFillImage(pStyle->m_sIcon, FALSE);
        }
        SortData();
    }
}

CPanelStyleSelectQuick::~CPanelStyleSelectQuick()
{
    PurgeDataList();
}

void CPanelStyleSelectQuick::PurgeDataList()
{
    int nNumData = m_lData.num;
    for (int nData = 0; nData < nNumData; nData++)
    {
        delete m_lData[nData];
    }
    m_lData.num = 0;
}

void CPanelStyleSelectQuick::ScrollOnePosition(BOOL bRight, BOOL bAppend)
{
    int nNumData = m_lData.num;
    if (nNumData < 2)
    {
        return;
    }
    GuiEventType eType = bAppend ? GUI_EVENT_TYPE_APPEND : GUI_EVENT_TYPE_REPLACE;
    int nCenter = m_nCenter + (bRight ? 1 : -1);
    if (nCenter < 0)
    {
        nCenter = nNumData - 1;
    }
    else
    {
        nCenter = nCenter % nNumData;
    }

    int nStyle = nCenter;
    CGuiExtent cFrom = m_cStyleExtents[bRight ? 4 : 2];
    CGuiExtent cTo = m_cStyleExtents[QUICKSELECT_CENTER];
    m_lblStyles[QUICKSELECT_CENTER].m_cEventScheduler.AddEventMove(cFrom, cTo, QUICKSELECT_MOVE_TIME, 0.0f, eType);
    m_lblStyles[QUICKSELECT_CENTER].m_cBorder.m_cParams.SetFillImage(m_lData[nStyle]->m_sIcon, FALSE);
    nStyle = (nStyle + 1) % m_lData.num;
    cFrom = m_cStyleExtents[bRight ? 5 : 3];
    cTo = m_cStyleExtents[4];
    m_lblStyles[4].m_cEventScheduler.AddEventMove(cFrom, cTo, QUICKSELECT_MOVE_TIME, 0.0f, eType);
    m_lblStyles[4].m_cBorder.m_cParams.SetFillImage(m_lData[nStyle]->m_sIcon, FALSE);
    nStyle = (nCenter + 2) % m_lData.num;
    cFrom = m_cStyleExtents[bRight ? 6 : 4];
    cTo = m_cStyleExtents[5];
    m_lblStyles[5].m_cEventScheduler.AddEventMove(cFrom, cTo, QUICKSELECT_MOVE_TIME, 0.0f, eType);
    m_lblStyles[5].m_cBorder.m_cParams.SetFillImage(m_lData[nStyle]->m_sIcon, FALSE);
    nStyle = (nCenter + m_lData.num - 1) % m_lData.num;
    cFrom = m_cStyleExtents[bRight ? 3 : 1];
    cTo = m_cStyleExtents[2];
    m_lblStyles[2].m_cEventScheduler.AddEventMove(cFrom, cTo, QUICKSELECT_MOVE_TIME, 0.0f, eType);
    m_lblStyles[2].m_cBorder.m_cParams.SetFillImage(m_lData[nStyle]->m_sIcon, FALSE);
    nStyle = (nCenter + m_lData.num - 2) % m_lData.num;
    cFrom = m_cStyleExtents[bRight ? 2 : 0];
    cTo = m_cStyleExtents[1];
    m_lblStyles[1].m_cEventScheduler.AddEventMove(cFrom, cTo, QUICKSELECT_MOVE_TIME, 0.0f, eType);
    m_lblStyles[1].m_cBorder.m_cParams.SetFillImage(m_lData[nStyle]->m_sIcon, FALSE);

    m_nCenter = nCenter;
    m_lblStyleName.m_cText.m_cParams.SetText(m_lData[m_nCenter]->m_sName);
}

void CPanelStyleSelectQuick::SortData()
{
    int nNumData = m_lData.num;
    for (int nData = 1; nData < nNumData; nData++)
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

BOOL CPanelStyleSelectQuick::SetCurrentStyleID(int nStyle)
{
    int nNumData = m_lData.num;
    int nData;
    for (nData = 0; nData < nNumData; nData++)
    {
        if (m_lData[nData]->m_nStyle == nStyle)
        {
            break;
        }
    }
    if (nData == nNumData)
    {
        nData = 0;
    }
    SetCenterIndex(nData, TRUE);
    return TRUE;
}

void CPanelStyleSelectQuick::SetCenterIndex(int nIndex, BOOL bInstant)
{
    int nNumData = m_lData.num;
    if (nIndex < 0 || nIndex >= nNumData)
    {
        return;
    }
    m_nCenter = nIndex;

    int nStyle = nIndex;
    CGuiExtent cExtent = m_cStyleExtents[QUICKSELECT_CENTER];
    m_lblStyles[QUICKSELECT_CENTER].SetExtent(cExtent);
    m_lblStyles[QUICKSELECT_CENTER].m_cBorder.m_cParams.SetFillImage(m_lData[nStyle]->m_sIcon, FALSE);
    nStyle = (nStyle + 1) % nNumData;
    cExtent = m_cStyleExtents[4];
    m_lblStyles[4].SetExtent(cExtent);
    m_lblStyles[4].m_cBorder.m_cParams.SetFillImage(m_lData[nStyle]->m_sIcon, FALSE);
    nStyle = (nStyle + 1) % nNumData;
    cExtent = m_cStyleExtents[5];
    m_lblStyles[5].SetExtent(cExtent);
    m_lblStyles[5].m_cBorder.m_cParams.SetFillImage(m_lData[nStyle]->m_sIcon, FALSE);
    nStyle = (nIndex + nNumData - 1) % nNumData;
    cExtent = m_cStyleExtents[2];
    m_lblStyles[2].SetExtent(cExtent);
    m_lblStyles[2].m_cBorder.m_cParams.SetFillImage(m_lData[nStyle]->m_sIcon, FALSE);
    cExtent = m_cStyleExtents[1];
    m_lblStyles[1].SetExtent(cExtent);
    m_lblStyles[1].m_cBorder.m_cParams.SetFillImage(m_lData[nStyle]->m_sIcon, FALSE);

    m_lblStyleName.m_cText.m_cParams.SetText(m_lData[m_nCenter]->m_sName);
}

void CPanelStyleSelectQuick::Open()
{
    m_lblBackground.m_cEventScheduler.AddEventMove(m_cOriginExtent, m_cBackgroundExtent, QUICKSELECT_MOVE_TIME, 0.0f, GUI_EVENT_TYPE_REPLACE);
}

void CPanelStyleSelectQuick::Close()
{
    m_lblBackground.m_cEventScheduler.AddEventMove(m_cBackgroundExtent, m_cOriginExtent, QUICKSELECT_MOVE_TIME, 0.0f, GUI_EVENT_TYPE_REPLACE);
}

void CPanelStyleSelectQuick::SetOriginExtent(CGuiExtent cExtent)
{
    m_cOriginExtent = cExtent;
    m_cOriginExtent.m_nLeft -= m_cExtent.m_nLeft;
    m_cOriginExtent.m_nTop -= m_cExtent.m_nTop;
}

// PC 0x0058A3F0
CPanelStyleSelectQuick2::~CPanelStyleSelectQuick2()
{
    PurgeDataList();
    CPanelCombatStyleSelector1* pSelector = m_pManager->AsWarriorsManager()->GetCombatStyleSelector();
    if (pSelector != NULL)
    {
        pSelector->ShowStyleName(TRUE);
        if (m_bFaded)
        {
            pSelector->m_cEventScheduler.AddEventFade(1.0f, 0.0f, 0.05f, 0.5f, 5.0f, GUI_EVENT_TYPE_REPLACE);
        }
    }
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

// PC 0x0058A520
void CPanelStyleSelectQuick2::LoadListBox()
{
    m_lbStyles.ClearItems();
    int nNumData = m_lData.num;
    CExoArrayList<CGuiControl*> lControls;
    lControls.SetSize(nNumData);
    CGuiControl* pProto = m_lbStyles.GetProtoItem();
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
        pButton->SetUserData(nData);
    }
    m_lbStyles.AddControls(lControls, TRUE, FALSE, FALSE, TRUE);
}

// PC 0x0058A6D0
void CPanelStyleSelectQuick2::InitData()
{
    CPlayerCreature* pPlayer = g_pAppBase->GetCampaign()->GetPlayerCreature();
    if (pPlayer != NULL)
    {
        PurgeDataList();
        int nNumStyles = pPlayer->GetStyleList().num;
        C2DA* pStyleTypes = g_pRules->Get2DArrays()->Get2DA(TWODA_STYLETYPES);
        for (int nStyle = 0; nStyle < nNumStyles; nStyle++)
        {
            if (pPlayer->m_lStyles[nStyle]->IsValid() && pPlayer->m_lStyles[nStyle]->GetDuration() <= 0)
            {
                int nStyleId = pPlayer->m_lStyles[nStyle]->m_nStyle;
                CStyleGroup* pGroup = g_pAppBase->GetCombat()->GetStyleGroup(nStyleId);
                BOOL bDisplay;
                if (pGroup != NULL && pStyleTypes->GetINTEntry(pGroup->GetType(), STYLETYPES_COLUMN_DISPLAY, &bDisplay) && bDisplay)
                {
                    CQuickChangeData* pData = new CQuickChangeData;
                    pData->m_nStyle = nStyleId;
                    CStyleDescriptor* pStyle = pPlayer->m_lStyles[nStyle];
                    pData->m_sName = g_pAppBase->GetTlkTable()->GetSimpleString(pStyle->m_nNameStrRef, TRUE, 0);
                    pData->m_sIcon = pStyle->m_sIcon;
                    pData->m_nLevel = pStyle->m_nLevel;
                    m_lData.Add(pData);
                }
            }
        }
        SortData();
    }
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
            m_lblIcons[nIcon].m_cBorder.m_cParams.SetFillImage(m_lData[pButton->GetUserData()]->m_sIcon, FALSE);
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
        int nData = pSelected->GetUserData();
        int nStyle = m_lData[nData]->m_nStyle;
        CPlayerCreature* pPlayer = g_pAppBase->GetCampaign()->GetPlayerCreature();
        pPlayer->m_cStyleMapping.m_anStyle[m_nSlot] = nStyle;
        if (m_pManager->AsWarriorsManager()->GetCombatStyleSelector() != NULL)
        {
            m_pManager->AsWarriorsManager()->GetCombatStyleSelector()->SetupIcons(FALSE);
            int nCurrent = nData > 0 ? m_lData[nData]->m_nStyle : pPlayer->GetCurrentStyle();
            if (pPlayer->GetCombatState())
            {
                m_pManager->AsWarriorsManager()->GetCombatStyleSelector()->PerformAction((unsigned char)m_nSlot, TRUE);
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
        if (pControl != NULL && m_lData[pControl->GetUserData()]->m_nStyle == nStyle)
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
        else if (m_lbStyles.GetSelectedItem() == 0)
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
        else if (m_lbStyles.GetSelectedItem() == m_lbStyles.GetNumItems() - 1)
        {
            SetActiveControl(&m_btnCancel, FALSE);
        }
        else
        {
            m_bPassInputToControl = TRUE;
        }
    }
}

// PC 0x00589D40
void CPanelStyleSelectQuick2::SetOriginExtent(CGuiExtent cExtent)
{
    CGuiExtent cNewExtent = m_cExtent;
    cNewExtent.m_nLeft = cExtent.m_nLeft - 2;
    cNewExtent.m_nTop = cExtent.m_nHeight - cNewExtent.m_nHeight + cExtent.m_nTop + 2;
    SetExtent(cNewExtent);
}

// cguimappingcross.cpp: the cross that maps a style to a style slot
#include "exobase.h"
#include "cguimanager.h"
#include "cguimappingcross.h"
#include "cguimessagebox.h"
#include "cpanelpcstyles.h"
#include "cpanelcombatstyleselector.h"
#include "cappbase.h"
#include "ccampaign.h"
#include "cplayercreature.h"
#include "cstyledescriptor.h"

// PC 0x00532A50
CPanelMappingCross::CPanelMappingCross(CManagerWarriors* pManager)
    : CGuiPanel(pManager)
{
    StartLoadFromLayout("stylemap");
    InitControl(m_lblTitle, "lTitle", TRUE);
    InitControl(m_lblUp, "LabelUp", TRUE);
    InitControl(m_lblDown, "LabelDown", TRUE);
    InitControl(m_lblLeft, "LabelLeft", TRUE);
    InitControl(m_lblRight, "LabelRight", TRUE);
    InitControl(m_lblNameUp, "LabelNameUp", TRUE);
    InitControl(m_lblNameDown, "LabelNameDown", TRUE);
    InitControl(m_lblNameRight, "LabelNameRight", TRUE);
    InitControl(m_lblNameLeft, "LabelNameLeft", TRUE);
    InitControl(m_lblA, "LabelA", TRUE);
    InitControl(m_lblAText, "LabelAText", TRUE);
    InitControl(m_lblB, "LabelB", TRUE);
    InitControl(m_lblBText, "LabelBText", TRUE);
    InitControl(m_lblB, "LabelDPad", TRUE);
    InitControl(m_lblBText, "LabelDPadText", TRUE);
    InitControl(m_lblInstructions, "lInstructions", TRUE);
    InitControl(m_lblStyleLvlT, "lStyleLvlT", TRUE);
    InitControl(m_lblStyleLvlB, "lStyleLvlB", TRUE);
    InitControl(m_lblStyleLvlR, "lStyleLvlR", TRUE);
    InitControl(m_lblStyleLvlL, "lStyleLvlL", TRUE);
    InitControl(m_lblCross, "LabelCross", TRUE);
    InitControl(m_lbStyles, "ListBoxStyles", TRUE);
    InitControl(m_lblReplace, "lReplace", TRUE);
    InitControl(m_lblReplaceName, "lReplaceName", TRUE);
    InitControl(m_lblReplaceLevel, "lReplaceLevel", TRUE);
    InitControl(m_lblTo, "lTo", TRUE);
    InitControl(m_lblToName, "lToName", TRUE);
    InitControl(m_lblToLevel, "lToLevel", TRUE);
    AddEvent(GUIEVENT_ACTIVATE, this, (PFNGUIEVENT)&CPanelMappingCross::OnAction);
    AddEvent(GUIEVENT_BACK, this, (PFNGUIEVENT)&CPanelMappingCross::OnBackButton);
    AddEvent(GUIEVENT_CANCEL, this, (PFNGUIEVENT)&CPanelMappingCross::OnBackButton);
    AddEvent(GUIEVENT_DOWN, this, (PFNGUIEVENT)&CPanelMappingCross::OnDown);
    AddEvent(GUIEVENT_UP, this, (PFNGUIEVENT)&CPanelMappingCross::OnUp);
    AddEvent(GUIEVENT_LEFT, this, (PFNGUIEVENT)&CPanelMappingCross::OnLeft);
    AddEvent(GUIEVENT_RIGHT, this, (PFNGUIEVENT)&CPanelMappingCross::OnRight);
    StopLoadFromLayout();
    SetupIcons();
    SetActiveControl(&m_lblCross, FALSE);
    m_nSlot = MAPPINGCROSS_NO_SLOT;
    m_lbStyles.SetEnabledFlag(FALSE);
}

// PC 0x00531D20
CPanelMappingCross::~CPanelMappingCross()
{
    g_pAppBase->GetGuiManager()->GetCombatStyleSelector()->SetupIcons(TRUE);
}

void CPanelMappingCross::Draw(float fElapsed)
{
    CGuiPanel::Draw(fElapsed);
}

void CPanelMappingCross::LoadStyle(int nSlot)
{
    CPlayerCreature* pPlayer = g_pAppBase->GetCampaign()->GetPlayerCreature();
    if (pPlayer != NULL)
    {
        int nStyle = pPlayer->m_cStyleMapping.m_anStyle[nSlot];
        if (nStyle != -1)
        {
            SetData(&m_aInfo[nSlot], nStyle);
        }
    }
}

void CPanelMappingCross::PerformAction(unsigned char nSlot)
{
    CResRef cIcon;
    if (nSlot < STYLEMAPPING_NUM_SLOTS)
    {
        CPlayerCreature* pPlayer = g_pAppBase->GetCampaign()->GetPlayerCreature();
        if (pPlayer != NULL)
        {
            int nStyle = pPlayer->m_cStyleMapping.m_anStyle[nSlot];
            if (nStyle != -1)
            {
                pPlayer->StartStyleSwitch(nStyle, 0, TRUE);
            }
            SetupIcons();
        }
    }
}

// PC 0x00532760
void CPanelMappingCross::OnMappingReplaceConfirmation(CGuiControl* pControl, long nParam)
{
    if (nParam > 0 && m_nSlot != MAPPINGCROSS_NO_SLOT)
    {
        if (g_pAppBase->GetCampaign()->GetPlayerCreature() != NULL && m_cCurrent.m_nStyle >= 0)
        {
            CPanelStyle* pStylePanel = (CPanelStyle*)g_pAppBase->GetGuiManager()->GetPanel(PANEL_STYLE);
            pStylePanel->MapCurrentStyle(m_nSlot);
        }
        g_pAppBase->GetGuiManager()->DeletePanel(PANEL_CONFIRMATION);
        g_pAppBase->GetGuiManager()->DeletePanel(PANEL_PC_STYLE_MAP);
        CManagerWarriors* pManager = g_pAppBase->GetGuiManager();
        if (pManager->m_pStyleChoices != NULL)
        {
            pManager->m_pStyleChoices->SetToBeDeleted(FALSE);
            pManager->m_pStyleChoices = NULL;
        }
        SetupIcons();
        CPanelCombatStyleSelector1* pSelector = (CPanelCombatStyleSelector1*)g_pAppBase->GetGuiManager()->GetCombatStyleSelector();
        if (pSelector != NULL)
        {
            pSelector->SetupIcons(TRUE);
        }
    }
}

void CPanelMappingCross::OnDelete(CGuiControl* pControl, long nParam)
{
    g_pAppBase->GetGuiManager()->NewPanel(PANEL_CONFIRMATION, 0);
    CPanelConfirmation* pConfirmation = (CPanelConfirmation*)g_pAppBase->GetGuiManager()->GetPanel(PANEL_CONFIRMATION);
    pConfirmation->SetTextLabel(122);
    pConfirmation->m_btnYes.AddEvent(GUIEVENT_ACTIVATE, this, (PFNGUIEVENT)&CPanelMappingCross::OnMappingRemoveConfirmation);
    pConfirmation->m_btnYes.AddEvent(GUIEVENT_MOUSE_CLICK, this, (PFNGUIEVENT)&CPanelMappingCross::OnMappingRemoveConfirmation);
}

void CPanelMappingCross::OnMappingRemoveConfirmation(CGuiControl* pControl, long nParam)
{
    if (nParam > 0)
    {
        if (m_nSlot != MAPPINGCROSS_NO_SLOT)
        {
            CPlayerCreature* pPlayer = g_pAppBase->GetCampaign()->GetPlayerCreature();
            if (pPlayer != NULL)
            {
                pPlayer->m_cStyleMapping.m_anStyle[m_nSlot] = -1;
            }
            SetupIcons();
        }
    }
}

void CPanelMappingCross::OnEnter(CGuiControl* pControl, long nParam)
{
    if (pControl == &m_lblUp)
    {
        m_nSlot = MAPPINGCROSS_UP;
    }
    else if (pControl == &m_lblDown)
    {
        m_nSlot = MAPPINGCROSS_DOWN;
    }
    else if (pControl == &m_lblLeft)
    {
        m_nSlot = MAPPINGCROSS_LEFT;
    }
    else if (pControl == &m_lblRight)
    {
        m_nSlot = MAPPINGCROSS_RIGHT;
    }
}

// PC 0x00532830
void CPanelMappingCross::OnLeft(CGuiControl* pControl, long nParam)
{
    if (nParam == 1 || nParam == -1)
    {
        m_nSlot = MAPPINGCROSS_LEFT;
        Hilight(MAPPINGCROSS_LEFT, TRUE);
    }
}

// PC 0x00532860
void CPanelMappingCross::OnRight(CGuiControl* pControl, long nParam)
{
    if (nParam == 1 || nParam == -1)
    {
        m_nSlot = MAPPINGCROSS_RIGHT;
        Hilight(MAPPINGCROSS_RIGHT, TRUE);
    }
}

// PC 0x00532890
void CPanelMappingCross::OnUp(CGuiControl* pControl, long nParam)
{
    if (nParam == 1 || nParam == -1)
    {
        m_nSlot = MAPPINGCROSS_UP;
        Hilight(MAPPINGCROSS_UP, TRUE);
    }
}

// PC 0x005328C0
void CPanelMappingCross::OnDown(CGuiControl* pControl, long nParam)
{
    if (nParam == 1 || nParam == -1)
    {
        m_nSlot = MAPPINGCROSS_DOWN;
        Hilight(MAPPINGCROSS_DOWN, TRUE);
    }
}

void CPanelMappingCross::SetTempStyle(int nTempStyle)
{
    SetData(&m_cCurrent, nTempStyle);
    for (int nSlot = 0; nSlot < MAPPINGCROSS_NUM_INFOS; nSlot++)
    {
        if (m_aInfo[nSlot].m_nStyle == nTempStyle)
        {
            m_aInfo[nSlot].m_nStyle = -1;
            m_aInfo[nSlot].m_nNameStrRef = 0;
            m_aInfo[nSlot].m_sIcon = "";
            m_aInfo[nSlot].m_nLevel = 0;
            m_aInfo[nSlot].m_sLevelIcon = "";
            SetDefaultData();
            break;
        }
    }
    m_lblToName.m_cText.m_cParams.SetStrRef(m_cCurrent.m_nNameStrRef);
    CExoString sLevelIcon = CExoString("ui_spoints_") + CExoString(m_cCurrent.m_nLevel - 1);
    m_lblToLevel.m_cBorder.m_cParams.SetFillImage(sLevelIcon);
    if (m_lblNameLeft.m_cText.m_cParams.m_sText.GetLength() <= 0)
    {
        OnLeft(NULL, 1);
    }
    else if (m_lblNameUp.m_cText.m_cParams.m_sText.GetLength() <= 0)
    {
        OnUp(NULL, 1);
    }
    else if (m_lblNameRight.m_cText.m_cParams.m_sText.GetLength() <= 0)
    {
        OnRight(NULL, 1);
    }
    else if (m_lblNameDown.m_cText.m_cParams.m_sText.GetLength() <= 0)
    {
        OnDown(NULL, 1);
    }
    else
    {
        OnLeft(NULL, 1);
    }
}

// PC 0x00531F70
void CPanelMappingCross::OnBackButton(CGuiControl* pControl, long nParam)
{
    if (nParam > 0)
    {
        CManagerWarriors* pManager = g_pAppBase->GetGuiManager();
        pManager->DeletePanel(GetPanelEnum());
        pManager = g_pAppBase->GetGuiManager();
        if (pManager->m_pStyleChoices != NULL)
        {
            pManager->m_pStyleChoices->SetToBeDeleted(FALSE);
            pManager->m_pStyleChoices = NULL;
        }
    }
}

// PC 0x005328F0
void CPanelMappingCross::OnAction(CGuiControl* pControl, long nParam)
{
    if (nParam > 0 && m_nSlot != MAPPINGCROSS_NO_SLOT)
    {
        CPlayerCreature* pPlayer = g_pAppBase->GetCampaign()->GetPlayerCreature();
        if (pPlayer != NULL)
        {
            int nMapped = pPlayer->m_cStyleMapping.m_anStyle[m_nSlot];
            if (nMapped != -1 && nMapped != m_cCurrent.m_nStyle)
            {
                g_pAppBase->GetGuiManager()->NewPanel(PANEL_CONFIRMATION, 0);
                CPanelConfirmation* pConfirmation = (CPanelConfirmation*)g_pAppBase->GetGuiManager()->GetPanel(PANEL_CONFIRMATION);
                pConfirmation->SetTextLabel(4241);
                pConfirmation->m_btnYes.AddEvent(GUIEVENT_ACTIVATE, this, (PFNGUIEVENT)&CPanelMappingCross::OnMappingReplaceConfirmation);
                pConfirmation->m_btnYes.AddEvent(GUIEVENT_MOUSE_CLICK, this, (PFNGUIEVENT)&CPanelMappingCross::OnMappingReplaceConfirmation);
            }
            else
            {
                CPanelStyle* pStylePanel = (CPanelStyle*)g_pAppBase->GetGuiManager()->GetPanel(PANEL_STYLE);
                pStylePanel->MapCurrentStyle(m_nSlot);
                CManagerWarriors* pManager = g_pAppBase->GetGuiManager();
                pManager->DeletePanel(GetPanelEnum());
                pManager = g_pAppBase->GetGuiManager();
                if (pManager->m_pStyleChoices != NULL)
                {
                    pManager->m_pStyleChoices->SetToBeDeleted(FALSE);
                    pManager->m_pStyleChoices = NULL;
                }
                SetupIcons();
            }
        }
    }
    else if (m_nSlot == MAPPINGCROSS_NO_SLOT)
    {
        g_pAppBase->GetGuiManager()->NewPanel(PANEL_CONFIRMATION, 0);
        CPanelConfirmation* pConfirmation = (CPanelConfirmation*)g_pAppBase->GetGuiManager()->GetPanel(PANEL_CONFIRMATION);
        pConfirmation->SetTextLabel(72175);
        pConfirmation->HideCancelButton(TRUE);
    }
}

// PC 0x00532220
void CPanelMappingCross::Hilight(int nDirection, BOOL bShowReplace)
{
    BOOL bReplace = bShowReplace && m_cCurrent.m_nStyle >= 0;
    SetDefaultData();
    m_lblReplaceName.m_cText.m_cParams.SetStrRef(m_aInfo[nDirection].m_nNameStrRef);
    int nLevel = m_aInfo[nDirection].m_nLevel;
    if (nLevel <= 1)
    {
        nLevel = 1;
    }
    CExoString sLevelIcon = CExoString("ui_spoints_") + CExoString(nLevel - 1);
    m_lblReplaceLevel.m_cBorder.m_cParams.SetFillImage(sLevelIcon);
    CExoString sCross;
    if (nDirection == MAPPINGCROSS_UP)
    {
        sCross = "ui_ex_cbaseu";
        if (bReplace)
        {
            m_lblUp.m_cBorder.m_cParams.SetFillImage(m_cCurrent.m_sIcon);
            m_lblNameUp.m_cText.m_cParams.SetStrRef(m_cCurrent.m_nNameStrRef);
            m_lblStyleLvlT.m_cBorder.m_cParams.SetFillImage(m_cCurrent.m_sLevelIcon);
        }
    }
    else if (nDirection == MAPPINGCROSS_DOWN)
    {
        sCross = "ui_ex_cbased";
        if (bReplace)
        {
            m_lblDown.m_cBorder.m_cParams.SetFillImage(m_cCurrent.m_sIcon);
            m_lblNameDown.m_cText.m_cParams.SetStrRef(m_cCurrent.m_nNameStrRef);
            m_lblStyleLvlB.m_cBorder.m_cParams.SetFillImage(m_cCurrent.m_sLevelIcon);
        }
    }
    else if (nDirection == MAPPINGCROSS_LEFT)
    {
        sCross = "ui_ex_cbasel";
        if (bReplace)
        {
            m_lblLeft.m_cBorder.m_cParams.SetFillImage(m_cCurrent.m_sIcon);
            m_lblNameLeft.m_cText.m_cParams.SetStrRef(m_cCurrent.m_nNameStrRef);
            m_lblStyleLvlL.m_cBorder.m_cParams.SetFillImage(m_cCurrent.m_sLevelIcon);
        }
    }
    else if (nDirection == MAPPINGCROSS_RIGHT)
    {
        sCross = "ui_ex_cbaser";
        if (bReplace)
        {
            m_lblRight.m_cBorder.m_cParams.SetFillImage(m_cCurrent.m_sIcon);
            m_lblNameRight.m_cText.m_cParams.SetStrRef(m_cCurrent.m_nNameStrRef);
            m_lblStyleLvlR.m_cBorder.m_cParams.SetFillImage(m_cCurrent.m_sLevelIcon);
        }
    }
    else
    {
        sCross = "ui_ex_cbase";
    }
    m_lblCross.m_cBorder.m_cParams.SetFillImage(sCross);
}

// PC 0x00531FC0
void CPanelMappingCross::SetDefaultData()
{
    m_lblUp.m_cBorder.m_cParams.SetFillImage(m_aInfo[MAPPINGCROSS_UP].m_sIcon);
    m_lblNameUp.m_cText.m_cParams.SetStrRef(m_aInfo[MAPPINGCROSS_UP].m_nNameStrRef);
    m_lblStyleLvlT.m_cBorder.m_cParams.SetFillImage(m_aInfo[MAPPINGCROSS_UP].m_sLevelIcon);
    m_lblDown.m_cBorder.m_cParams.SetFillImage(m_aInfo[MAPPINGCROSS_DOWN].m_sIcon);
    m_lblNameDown.m_cText.m_cParams.SetStrRef(m_aInfo[MAPPINGCROSS_DOWN].m_nNameStrRef);
    m_lblStyleLvlB.m_cBorder.m_cParams.SetFillImage(m_aInfo[MAPPINGCROSS_DOWN].m_sLevelIcon);
    m_lblLeft.m_cBorder.m_cParams.SetFillImage(m_aInfo[MAPPINGCROSS_LEFT].m_sIcon);
    m_lblNameLeft.m_cText.m_cParams.SetStrRef(m_aInfo[MAPPINGCROSS_LEFT].m_nNameStrRef);
    m_lblStyleLvlL.m_cBorder.m_cParams.SetFillImage(m_aInfo[MAPPINGCROSS_LEFT].m_sLevelIcon);
    m_lblRight.m_cBorder.m_cParams.SetFillImage(m_aInfo[MAPPINGCROSS_RIGHT].m_sIcon);
    m_lblNameRight.m_cText.m_cParams.SetStrRef(m_aInfo[MAPPINGCROSS_RIGHT].m_nNameStrRef);
    m_lblStyleLvlR.m_cBorder.m_cParams.SetFillImage(m_aInfo[MAPPINGCROSS_RIGHT].m_sLevelIcon);
}

// PC 0x00532130
ePanelTypes CPanelMappingCross::GetPanelEnum()
{
    return PANEL_PC_STYLE_MAP;
}

// PC 0x00532530
BOOL CPanelMappingCross::SetData(CStyleMapInfo* pInfo, int nStyle)
{
    if (pInfo == NULL)
    {
        return FALSE;
    }
    CPlayerCreature* pPlayer = g_pAppBase->GetCampaign()->GetPlayerCreature();
    if (pPlayer == NULL)
    {
        return FALSE;
    }
    int nIndex = pPlayer->GetStyleIndexOfStyleID(nStyle);
    CStyleDescriptor* pStyle = pPlayer->m_lStyles[nIndex];
    pInfo->m_nStyle = nStyle;
    pInfo->m_nNameStrRef = pStyle->m_nNameStrRef;
    pInfo->m_sIcon = pStyle->m_sIcon;
    pInfo->m_nLevel = pStyle->m_nLevel;
    pInfo->m_sLevelIcon = CExoString("ui_spoints_") + CExoString(pInfo->m_nLevel - 1);
    return TRUE;
}

// PC 0x00532680
void CPanelMappingCross::SetupIcons()
{
    if (g_pAppBase->GetCampaign()->GetPlayerCreature() == NULL)
    {
        return;
    }
    CPlayerCreature* pPlayer = g_pAppBase->GetCampaign()->GetPlayerCreature();
    if (pPlayer != NULL && pPlayer->m_cStyleMapping.m_anStyle[MAPPINGCROSS_UP] != -1)
    {
        SetData(&m_aInfo[MAPPINGCROSS_UP], pPlayer->m_cStyleMapping.m_anStyle[MAPPINGCROSS_UP]);
    }
    pPlayer = g_pAppBase->GetCampaign()->GetPlayerCreature();
    if (pPlayer != NULL && pPlayer->m_cStyleMapping.m_anStyle[MAPPINGCROSS_DOWN] != -1)
    {
        SetData(&m_aInfo[MAPPINGCROSS_DOWN], pPlayer->m_cStyleMapping.m_anStyle[MAPPINGCROSS_DOWN]);
    }
    pPlayer = g_pAppBase->GetCampaign()->GetPlayerCreature();
    if (pPlayer != NULL && pPlayer->m_cStyleMapping.m_anStyle[MAPPINGCROSS_LEFT] != -1)
    {
        SetData(&m_aInfo[MAPPINGCROSS_LEFT], pPlayer->m_cStyleMapping.m_anStyle[MAPPINGCROSS_LEFT]);
    }
    pPlayer = g_pAppBase->GetCampaign()->GetPlayerCreature();
    if (pPlayer != NULL && pPlayer->m_cStyleMapping.m_anStyle[MAPPINGCROSS_RIGHT] != -1)
    {
        SetData(&m_aInfo[MAPPINGCROSS_RIGHT], pPlayer->m_cStyleMapping.m_anStyle[MAPPINGCROSS_RIGHT]);
    }
    SetDefaultData();
}

// PC 0x00532180
inline CStyleMapInfo::CStyleMapInfo()
{
    m_nStyle = -1;
    m_nNameStrRef = 0;
    m_sIcon = "";
    m_nLevel = 0;
    m_sLevelIcon = "";
}

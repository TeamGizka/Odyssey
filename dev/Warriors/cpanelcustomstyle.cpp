///////////////////////////////////////////////////////////////////////////////
//  cpanelcustomstyle.cpp
//
//  The panel of the combat styles of a character made by the player.
///////////////////////////////////////////////////////////////////////////////

#include <windows.h>
#include "exobase.h"
#include "exo2da.h"
#include "cguimanager.h"
#include "cguimessagebox.h"
#include "cpanelcharselect.h"
#include "cpanelcustomstats.h"
#include "cpanelcustomstyle.h"
#include "cpanelmodelview.h"
#include "crules.h"

// The help texts of the controls.
#define STRREF_HELP_ACCEPT          130102
#define STRREF_HELP_SELECT_TWO      130103
#define STRREF_HELP_BACK            130059
#define STRREF_HELP_HELP            130104
#define STRREF_HELP_SELECT_STYLE    130105
#define STRREF_HELP_UNSELECT_STYLE  130106

#define STRREF_STYLES_DESCRIPTION   130101
#define STRREF_STYLE_LOCKED         73179
#define STRREF_ACCEPT_CHARACTER     95879

// The columns of stylesuperlist.2da.
#define STYLES_NAME                 1
#define STYLES_DESCRIPTION          2
#define STYLES_ICON                 3
#define STYLES_CUSTOM               11

// STYLES_CUSTOM: the style is offered, or belongs to every character.
#define STYLE_CUSTOM_NONE           0
#define STYLE_CUSTOM_LOCKED         2

// The room for the model above the panel.
#define MODELVIEW_TOP               -16

//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//

// PC 0x0054CF40
CPanelCustomStyle::CPanelCustomStyle(CManagerWarriors* pManager)
    : CGuiPanel(pManager)
{
    m_pCustomData = NULL;
    Load2DAInfo();
    StartLoadFromLayout("lti_char_style");
    InitControl(m_btnDone, "ButtonDone", TRUE);
    InitControl(m_btnBack, "ButtonBack", TRUE);
    InitControl(m_btnHelp, "ButtonHelp", TRUE);
    m_btnDone.AddEvent(GUIEVENT_ACTIVATE, this, (PFNGUIEVENT)&CPanelCustomStyle::OnA);
    m_btnDone.AddEvent(GUIEVENT_SELECT, this, (PFNGUIEVENT)&CPanelCustomStyle::OnA);
    m_btnDone.AddEvent(GUIEVENT_ACTIVE_ON, this, (PFNGUIEVENT)&CPanelCustomStyle::OnEnter);
    m_btnBack.AddEvent(GUIEVENT_ACTIVATE, this, (PFNGUIEVENT)&CPanelCustomStyle::OnB);
    m_btnBack.AddEvent(GUIEVENT_SELECT, this, (PFNGUIEVENT)&CPanelCustomStyle::OnB);
    m_btnBack.AddEvent(GUIEVENT_ACTIVE_ON, this, (PFNGUIEVENT)&CPanelCustomStyle::OnEnter);
    m_btnHelp.AddEvent(GUIEVENT_ACTIVATE, this, (PFNGUIEVENT)&CPanelCustomStyle::OnHelp);
    m_btnHelp.AddEvent(GUIEVENT_SELECT, this, (PFNGUIEVENT)&CPanelCustomStyle::OnHelp);
    m_btnHelp.AddEvent(GUIEVENT_ACTIVE_ON, this, (PFNGUIEVENT)&CPanelCustomStyle::OnEnter);
    InitControl(m_lblTitle, "lTitle", TRUE);
    InitControl(m_lbDesc, "lbDesc", TRUE);
    AddEvent(GUIEVENT_RSTICK_UP, this, (PFNGUIEVENT)&CPanelCustomStyle::OnRStickUp);
    AddEvent(GUIEVENT_RSTICK_DOWN, this, (PFNGUIEVENT)&CPanelCustomStyle::OnRStickDown);
    AddEvent(GUIEVENT_MOUSE_MIDDLE_DOWN, this, (PFNGUIEVENT)&CPanelCustomStyle::OnB);
    AddEvent(GUIEVENT_BACK, this, (PFNGUIEVENT)&CPanelCustomStyle::OnB);
    AddEvent(GUIEVENT_PAGE_UP, this, (PFNGUIEVENT)&CPanelCustomStyle::OnPageUp);
    AddEvent(GUIEVENT_PAGE_DOWN, this, (PFNGUIEVENT)&CPanelCustomStyle::OnPageDown);
    FillStyles();
    PreselectLockedStyles();
    StopLoadFromLayout();
    SetActiveControl(&m_lButtons[0], FALSE);
    GrabModelView();
}

// PC 0x0054C5D0
CPanelCustomStyle::~CPanelCustomStyle()
{
    if (m_pManager->AsWarriorsManager()->GetModelView() != NULL)
    {
        m_pManager->AsWarriorsManager()->GetModelView()->RemoveParentPanel(this);
    }
    ClearStyleDataArray();
}

void CPanelCustomStyle::GrabModelView()
{
    CPanelModelView* pModelView = m_pManager->AsWarriorsManager()->GetModelView();
    if (pModelView == NULL)
    {
        m_pManager->AsWarriorsManager()->NewPanel(PANEL_MODEL_VIEW, 0);
        pModelView = m_pManager->AsWarriorsManager()->GetModelView();
    }
    pModelView->AddParentPanel(this);
}

// PC 0x0054BD50
void CPanelCustomStyle::SetExtent(const CGuiExtent& cExtent)
{
    CGuiPanel::SetExtent(m_cExtent);
    PlaceModelView();
}

// PC 0x0054B9C0
void CPanelCustomStyle::OnStyleClicked(CGuiControl* pControl, long nParam)
{
    SetActiveControl(pControl, TRUE);
}

// PC 0x0054B9D0
void CPanelCustomStyle::OnPageUp(CGuiControl* pControl, long nParam)
{
    m_bPassInputToControl = FALSE;
    m_lbDesc.HandleInputEvent(GUIEVENT_PAGE_UP, nParam);
}

// PC 0x0054B9F0
void CPanelCustomStyle::OnPageDown(CGuiControl* pControl, long nParam)
{
    m_bPassInputToControl = FALSE;
    m_lbDesc.HandleInputEvent(GUIEVENT_PAGE_DOWN, nParam);
}

// PC 0x0054CB30
void CPanelCustomStyle::FillStyles()
{
    CExoString sButton("bStyle");
    CExoString sIcon("lStyleIcon");
    int nCount = m_lStyleData.num;
    m_lButtons.SetSize(nCount);
    m_lIcons.SetSize(nCount);
    for (int nStyle = 0; nStyle < nCount; nStyle++)
    {
        CustomStyleData* pStyle = m_lStyleData[nStyle];
        CExoString sButtonName = sButton + CExoString(nStyle + 1);
        CExoString sIconName = sIcon + CExoString(nStyle + 1);
        InitControl(m_lButtons[nStyle], sButtonName, TRUE);
        InitControl(m_lIcons[nStyle], sIconName, TRUE);
        m_lButtons[nStyle].AddEvent(GUIEVENT_ACTIVE_ON, this, (PFNGUIEVENT)&CPanelCustomStyle::OnEnter);
        m_lButtons[nStyle].AddEvent(GUIEVENT_ACTIVE_OFF, this, (PFNGUIEVENT)&CPanelCustomStyle::OnExit);
        m_lButtons[nStyle].AddEvent(GUIEVENT_SELECT_UP, this, (PFNGUIEVENT)&CPanelCustomStyle::OnX);
        m_lButtons[nStyle].AddEvent(GUIEVENT_ACTIVATE, this, (PFNGUIEVENT)&CPanelCustomStyle::OnX);
        m_lButtons[nStyle].AddEvent(GUIEVENT_SELECT, this, (PFNGUIEVENT)&CPanelCustomStyle::OnStyleClicked);
        CGuiButton& cButton = m_lButtons[nStyle];
        cButton.SetMouseClicks(TRUE);
        cButton.SetSelectable(TRUE);
        m_lButtons[nStyle].m_cText.m_cParams.SetStrRef(pStyle->m_nNameStrRef);
        CGuiControl& cControl = m_lButtons[nStyle];
        cControl.SetUserData((long)pStyle);
        CGuiLabel& cIcon = m_lIcons[nStyle];
        cIcon.SetMouseClicks(TRUE);
        m_lIcons[nStyle].AddEvent(GUIEVENT_SELECT, this, (PFNGUIEVENT)&CPanelCustomStyle::OnX);
    }
    SyncControls();
}

// PC 0x0054BA10
void CPanelCustomStyle::ShowMessage(unsigned long nStrRef)
{
    m_pManager->AsWarriorsManager()->NewPanel(PANEL_CONFIRMATION, 0);
    CPanelConfirmation* pPanel = m_pManager->AsWarriorsManager()->GetConfirmation();
    pPanel->SetTextLabel(nStrRef);
    pPanel->HideCancelButton(TRUE);
}

// PC 0x0054BA50
void CPanelCustomStyle::SetDescription(unsigned long nStrRef)
{
    m_lbDesc.ClearItems();
    CGuiLabel* pProto = m_lbDesc.GetProtoItem()->AsLabel();
    EXOASSERTMSG(pProto, "Desc listbox proto item is not a label");
    CGuiLabel* pLabel = new CGuiLabel;
    pLabel->Initialize(pProto->m_cExtent, pProto);
    if (nStrRef == 0)
    {
        pLabel->m_cText.m_cParams.SetStrRef(STRREF_STYLES_DESCRIPTION);
    }
    else
    {
        pLabel->m_cText.m_cParams.SetStrRef(nStrRef);
    }
    CGuiExtent cExtent = pLabel->m_cExtent;
    cExtent.m_nHeight = pLabel->m_cText.GetIdealHeight(-1);
    pLabel->SetExtent(cExtent);
    m_lbDesc.AddControls((CGuiControl**)&pLabel, 1, TRUE, FALSE, FALSE, TRUE);
    if (cExtent.m_nHeight > m_lbDesc.m_cExtent.m_nHeight)
    {
        m_lbDesc.SetItemsOversized(TRUE);
    }
    else
    {
        m_lbDesc.SetItemsOversized(FALSE);
    }
}

// PC 0x0054BBA0
void CPanelCustomStyle::OnRStickUp(CGuiControl* pControl, long nParam)
{
    if (nParam == 1 || nParam == 3)
    {
        m_lbDesc.HandleInputEvent(GUIEVENT_UP, 1);
    }
}

// PC 0x0054BBD0
void CPanelCustomStyle::OnRStickDown(CGuiControl* pControl, long nParam)
{
    if (nParam == -1 || nParam == -3)
    {
        m_lbDesc.HandleInputEvent(GUIEVENT_DOWN, 1);
    }
}

// The body is the one of the character summary.
void CPanelCustomStyle::PlaceModelView()
{
    CPanelModelView* pModelView = m_pManager->AsWarriorsManager()->GetModelView();
    if (pModelView->GetCurrentParent() == this)
    {
        pModelView->SetExtent(CGuiExtent(0, MODELVIEW_TOP, m_cExtent.m_nLeft, m_cExtent.m_nHeight));
    }
}

void CPanelCustomStyle::OnExit(CGuiControl* pControl, long nParam)
{
}

// PC 0x0054BC00
void CPanelCustomStyle::OnAcceptChar(CGuiControl* pControl, long nParam)
{
    if (nParam == 1 || nParam == (long)&CGuiManager::m_MouseInfo)
    {
        m_pManager->AsWarriorsManager()->DeletePanel(PANEL_CONFIRMATION);
        if (m_pManager->AsWarriorsManager()->GetModelView() != NULL)
        {
            m_pManager->AsWarriorsManager()->GetModelView()->RemoveParentPanel(this);
        }
        m_pManager->AsWarriorsManager()->DeletePanel(PANEL_CUSTOM_STYLE);
        if (m_pManager->AsWarriorsManager()->GetPanel(PANEL_CHARACTER_SELECT) != NULL)
        {
            m_pManager->AsWarriorsManager()->GetCharacterSelect()->UseCustomData();
            m_pManager->AsWarriorsManager()->GetCharacterSelect()->StartKeyboard();
        }
    }
}

void CPanelCustomStyle::CloseDown()
{
    if (m_pManager->AsWarriorsManager()->GetModelView() != NULL)
    {
        m_pManager->AsWarriorsManager()->GetModelView()->RemoveParentPanel(this);
    }
    m_pManager->AsWarriorsManager()->DeletePanel(PANEL_CUSTOM_STYLE);
}

void CPanelCustomStyle::OnY(CGuiControl* pControl, long nParam)
{
    if (nParam == 1 || nParam == (long)&CGuiManager::m_MouseInfo)
    {
        if (m_pCustomData != NULL)
        {
            if (m_pCustomData->m_nStyle2 >= 0)
            {
                m_pCustomData->m_nStyle2 = -1;
            }
            else if (m_pCustomData->m_nStyle1 >= 0)
            {
                m_pCustomData->m_nStyle1 = -1;
            }
            SyncControls();
        }
    }
}

void CPanelCustomStyle::OnEnterStyle(CGuiControl* pControl, long nParam)
{
    CGuiLabelHilight* pLabel;
    if (pControl != NULL && (pLabel = pControl->AsLabelHilight()) != NULL)
    {
        SetDescription(g_pRules->Get2DArrays()->GetStyleSuperListTable()->GetINTEntry(pLabel->GetUserData(), STYLES_DESCRIPTION));
    }
}

void CPanelCustomStyle::UpdateAText()
{
}

void CPanelCustomStyle::UpdateYText()
{
}

void CPanelCustomStyle::UpdateXText()
{
}

// PC 0x0054BD70
void CPanelCustomStyle::OnHelp(CGuiControl* pControl, long nParam)
{
    if (nParam == 1 || nParam == (long)&CGuiManager::m_MouseInfo)
    {
        SetDescription(0);
    }
}

// PC 0x0054BD90
void CPanelCustomStyle::OnA(CGuiControl* pControl, long nParam)
{
    if (nParam == 1 || nParam == (long)&CGuiManager::m_MouseInfo)
    {
        if (m_pCustomData->m_nStyle2 >= 0)
        {
            m_pManager->AsWarriorsManager()->NewPanel(PANEL_CONFIRMATION, 0);
            CPanelConfirmation* pPanel = m_pManager->AsWarriorsManager()->GetConfirmation();
            pPanel->SetTextLabel(STRREF_ACCEPT_CHARACTER);
            pPanel->m_btnYes.AddEvent(GUIEVENT_ACTIVATE, this, (PFNGUIEVENT)&CPanelCustomStyle::OnAcceptChar);
            pPanel->m_btnYes.AddEvent(GUIEVENT_MOUSE_CLICK, this, (PFNGUIEVENT)&CPanelCustomStyle::OnAcceptChar);
            pPanel->m_btnYes.AddEvent(GUIEVENT_SELECT, this, (PFNGUIEVENT)&CPanelCustomStyle::OnAcceptChar);
        }
    }
}

// PC 0x0054BE20
void CPanelCustomStyle::OnB(CGuiControl* pControl, long nParam)
{
    if (nParam == 1 || nParam == (long)&CGuiManager::m_MouseInfo)
    {
        CCustomizeData* pCustomData = m_pCustomData;
        if (pCustomData != NULL)
        {
            pCustomData->m_nStyle1 = -1;
            pCustomData->m_nStyle2 = -1;
        }
        if (m_pManager->AsWarriorsManager()->GetModelView() != NULL)
        {
            m_pManager->AsWarriorsManager()->GetModelView()->RemoveParentPanel(this);
        }
        m_pManager->AsWarriorsManager()->DeletePanel(PANEL_CUSTOM_STYLE);
        m_pManager->AsWarriorsManager()->NewPanel(PANEL_CUSTOM_STATS, 0);
        m_pManager->AsWarriorsManager()->GetCustomStats()->SetCustomData(m_pCustomData);
    }
}

// PC 0x0054BEC0
void CPanelCustomStyle::OnEnter(CGuiControl* pControl, long nParam)
{
    if (pControl == &m_btnDone)
    {
        if (m_pCustomData != NULL && m_pCustomData->m_nStyle2 >= 0)
        {
            m_pManager->AsWarriorsManager()->SetHelpBarText(STRREF_HELP_ACCEPT);
        }
        else
        {
            m_pManager->AsWarriorsManager()->SetHelpBarText(STRREF_HELP_SELECT_TWO);
        }
    }
    else if (pControl == &m_btnBack)
    {
        m_pManager->AsWarriorsManager()->SetHelpBarText(STRREF_HELP_BACK);
    }
    else if (pControl == &m_btnHelp)
    {
        m_pManager->AsWarriorsManager()->SetHelpBarText(STRREF_HELP_HELP);
    }
    else if (pControl->AsLabel() != NULL)
    {
        if (pControl == &m_lIcons[0])
        {
            m_pManager->AsWarriorsManager()->SetHelpBarText(STRREF_STYLE_LOCKED);
        }
        else
        {
            int nStyle;
            for (nStyle = 1; nStyle < m_lIcons.num; nStyle++)
            {
                if (pControl == &m_lIcons[nStyle])
                {
                    break;
                }
            }
            if (nStyle < m_lIcons.num)
            {
                CustomStyleData* pStyle = (CustomStyleData*)m_lButtons[nStyle].GetUserData();
                CGuiLabel* pIcon = &m_lIcons[nStyle];
                if (pIcon->m_cBorder.m_cParams.m_cFillImage == pStyle->m_sSelectedIcon)
                {
                    m_pManager->AsWarriorsManager()->SetHelpBarText(STRREF_HELP_SELECT_STYLE);
                }
                else
                {
                    m_pManager->AsWarriorsManager()->SetHelpBarText(STRREF_HELP_UNSELECT_STYLE);
                }
            }
        }
    }
    CGuiButton* pButton;
    if (pControl != NULL && (pButton = pControl->AsButton()) != NULL)
    {
        CustomStyleData* pStyle = (CustomStyleData*)pButton->GetUserData();
        if (pStyle != NULL)
        {
            int nStrRef;
            SetDescription(g_pRules->Get2DArrays()->GetStyleSuperListTable()->GetINTEntry(pStyle->m_nStyle, STYLES_DESCRIPTION));
        }
    }
}

// PC 0x0054C710
void CPanelCustomStyle::Load2DAInfo()
{
    ClearStyleDataArray();
    CExoString sIcon;
    C2DA* pStyleTable = g_pRules->Get2DArrays()->GetStyleSuperListTable();
    int nRows = pStyleTable->GetNumRows();
    for (int nRow = 0; nRow < nRows; nRow++)
    {
        int nCustom;
        pStyleTable->GetINTEntry(nRow, STYLES_CUSTOM, &nCustom);
        if (nCustom != STYLE_CUSTOM_NONE)
        {
            int nValue;
            int nNameStrRef = pStyleTable->GetINTEntry(nRow, STYLES_NAME, &nValue) ? nValue : 0;
            pStyleTable->GetCExoStringEntry(nRow, STYLES_ICON, &sIcon);
            CustomStyleData* pStyle = new CustomStyleData;
            pStyle->m_nStyle = nRow;
            pStyle->m_sSelectedIcon = sIcon + "c";
            pStyle->m_sIcon = sIcon + "d";
            pStyle->m_bLocked = nCustom == STYLE_CUSTOM_LOCKED;
            pStyle->m_nNameStrRef = nNameStrRef;
            m_lStyleData.Add(pStyle);
        }
    }
    Sort2DAInfo();
}

// PC 0x0054C070
void CPanelCustomStyle::Sort2DAInfo()
{
    int nCount = m_lStyleData.num;
    for (int nStyle = 0; nStyle < nCount; nStyle++)
    {
        if (!m_lStyleData[nStyle]->m_bLocked)
        {
            for (int nNext = nStyle + 1; nNext < nCount; nNext++)
            {
                if (m_lStyleData[nNext]->m_bLocked)
                {
                    CustomStyleData* pStyle = m_lStyleData[nStyle];
                    m_lStyleData[nStyle] = m_lStyleData[nNext];
                    m_lStyleData[nNext] = pStyle;
                    break;
                }
            }
        }
    }
}

// PC 0x0054C1E0
void CPanelCustomStyle::SyncControls()
{
    int nCount = m_lButtons.num;
    for (int nStyle = 0; nStyle < nCount; nStyle++)
    {
        CustomStyleData* pStyle = (CustomStyleData*)m_lButtons[nStyle].GetUserData();
        BOOL bSelected = m_pCustomData != NULL && (pStyle->m_bLocked || m_pCustomData->m_nStyle1 == pStyle->m_nStyle || m_pCustomData->m_nStyle2 == pStyle->m_nStyle);
        if (!bSelected)
        {
            m_lIcons[nStyle].m_cBorder.m_cParams.SetFillImage(pStyle->m_sIcon);
        }
        else
        {
            m_lIcons[nStyle].m_cBorder.m_cParams.SetFillImage(pStyle->m_sSelectedIcon);
        }
    }
    if (m_pCustomData != NULL && m_pCustomData->m_nStyle2 >= 0)
    {
        m_btnDone.SetAlpha(1.0f);
    }
    else
    {
        m_btnDone.SetAlpha(0.3f);
    }
}

// PC 0x0054C320
void CPanelCustomStyle::PreselectLockedStyles()
{
    if (m_pCustomData != NULL)
    {
        int nCount = m_lStyleData.num;
        int nSlot = 1;
        for (int nStyle = 0; nStyle < nCount; nStyle++)
        {
            if (m_lStyleData[nStyle]->m_bLocked)
            {
                switch (nSlot)
                {
                case 1:
                    m_pCustomData->m_nStyle1 = m_lStyleData[nStyle]->m_nStyle;
                    break;
                case 2:
                    m_pCustomData->m_nStyle2 = m_lStyleData[nStyle]->m_nStyle;
                    break;
                }
                nSlot++;
            }
        }
    }
}

// PC 0x0054C420
void CPanelCustomStyle::SetCustomData(CCustomizeData* pCustomData)
{
    m_pCustomData = pCustomData;
    PreselectLockedStyles();
    SyncControls();
}

// PC 0x0054C440
void CPanelCustomStyle::OnX(CGuiControl* pControl, long nParam)
{
    if (nParam == 1 || nParam == (long)&CGuiManager::m_MouseInfo)
    {
        if (m_pCustomData != NULL && pControl != NULL)
        {
            if (pControl->AsLabel() != NULL)
            {
                int nStyle;
                for (nStyle = 0; nStyle < m_lIcons.num; nStyle++)
                {
                    if (m_lIcons[nStyle].GetID() == pControl->GetID())
                    {
                        break;
                    }
                }
                if (nStyle < m_lIcons.num)
                {
                    SetActiveControl(&m_lButtons[nStyle], FALSE);
                }
                else
                {
                    OutputDebugString("Couldn't find index of selected label in style icon list!\n");
                    return;
                }
            }
            CustomStyleData* pStyle = (CustomStyleData*)m_pActiveControl->GetUserData();
            if (pStyle != NULL)
            {
                if (!pStyle->m_bLocked)
                {
                    m_pCustomData->m_nStyle2 = pStyle->m_nStyle;
                    SyncControls();
                }
                else
                {
                    ShowMessage(STRREF_STYLE_LOCKED);
                }
            }
        }
    }
}

// PC 0x0054C550
void CPanelCustomStyle::ClearStyleDataArray()
{
    int nCount = m_lStyleData.num;
    for (int nStyle = 0; nStyle < nCount; nStyle++)
    {
        delete m_lStyleData[nStyle];
    }
    m_lStyleData.num = 0;
}

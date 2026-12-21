///////////////////////////////////////////////////////////////////////////////
//  cpanelcustomstats.cpp
//
//  The panel of the abilities of a character made by the player.
///////////////////////////////////////////////////////////////////////////////

#include "exobase.h"
#include "cguimanager.h"
#include "cguimessagebox.h"
#include "cpanelcharselect.h"
#include "cpanelcustomstats.h"
#include "cpanelcustomstyle.h"
#include "cpanelmodelview.h"
#include "cappbase.h"
#include "cwartlktable.h"

// The help texts of the controls.
#define STRREF_HELP_ABILITY         130107
#define STRREF_HELP_ASSIGN_POINTS   130108
#define STRREF_HELP_ACCEPT          130109
#define STRREF_HELP_BACK            130110
#define STRREF_HELP_HELP            130104

#define STRREF_SPEND_POINTS         66885
#define STRREF_BODY_DESCRIPTION     61466
#define STRREF_MIND_DESCRIPTION     61468
#define STRREF_SPIRIT_DESCRIPTION   61471
#define STRREF_STATS_DESCRIPTION    130659
#define STRREF_AVAILABLE_POINTS     2343

// The abilities of a new character: ten points, two to six for each.
#define ABILITY_TOTAL               10
#define ABILITY_MIN                 2
#define ABILITY_MAX                 6

// Health, focus and chi of an ability: ten points each, from ten on.
#define ABILITY_BASE                10
#define ABILITY_POINTS              10.0f

// The seconds a bar takes to its new value.
#define ABILITY_BAR_TIME            0.15f

// The room for the model above the panel.
#define MODELVIEW_TOP               -16

// PC 0x0054A020
void CPanelCustomStats::OnA(CGuiControl* pControl, long nParam)
{
    if (nParam == 1 || nParam == (long)&CGuiManager::m_MouseInfo)
    {
        if (m_nAvailablePoints <= 0)
        {
            if (m_pCustomData != NULL)
            {
                m_pCustomData->m_nBody = m_pbBody.m_nCurValue;
                m_pCustomData->m_nMind = m_pbMind.m_nCurValue;
                m_pCustomData->m_nSpirit = m_pbSpirit.m_nCurValue;
            }
            m_pManager->AsWarriorsManager()->DeletePanel(PANEL_CUSTOM_STATS);
            m_pManager->AsWarriorsManager()->NewPanel(PANEL_CUSTOM_STYLE, 0);
            m_pManager->AsWarriorsManager()->GetCustomStyle()->SetCustomData(m_pCustomData);
        }
        else
        {
            m_pManager->AsWarriorsManager()->NewPanel(PANEL_CONFIRMATION, 0);
            CPanelConfirmation* pPanel = m_pManager->AsWarriorsManager()->GetConfirmation();
            pPanel->HideCancelButton(TRUE);
            pPanel->SetTextLabel(STRREF_SPEND_POINTS);
        }
    }
}

// PC 0x0054A100
void CPanelCustomStats::PlaceSelectButtons()
{
    CGuiExtent cExtent = m_pbBody.m_cExtent;
    int nBorder = m_btnBody.m_cHilite.m_cParams.GetBorderDim();
    cExtent.m_nLeft -= nBorder;
    cExtent.m_nTop -= nBorder;
    cExtent.m_nWidth += nBorder * 2;
    cExtent.m_nHeight += nBorder * 2;
    m_btnBody.SetExtent(cExtent);
    cExtent = m_pbMind.m_cExtent;
    nBorder = m_btnMind.m_cHilite.m_cParams.GetBorderDim();
    cExtent.m_nLeft -= nBorder;
    cExtent.m_nTop -= nBorder;
    cExtent.m_nWidth += nBorder * 2;
    cExtent.m_nHeight += nBorder * 2;
    m_btnMind.SetExtent(cExtent);
    cExtent = m_pbSpirit.m_cExtent;
    nBorder = m_btnSpirit.m_cHilite.m_cParams.GetBorderDim();
    cExtent.m_nLeft -= nBorder;
    cExtent.m_nTop -= nBorder;
    cExtent.m_nWidth += nBorder * 2;
    cExtent.m_nHeight += nBorder * 2;
    m_btnSpirit.SetExtent(cExtent);
}

// PC 0x0054A210
void CPanelCustomStats::OnPageUp(CGuiControl* pControl, long nParam)
{
    m_bPassInputToControl = FALSE;
    m_lbStatDesc.HandleInputEvent(GUIEVENT_PAGE_UP, nParam);
}

// PC 0x0054A230
void CPanelCustomStats::OnPageDown(CGuiControl* pControl, long nParam)
{
    m_bPassInputToControl = FALSE;
    m_lbStatDesc.HandleInputEvent(GUIEVENT_PAGE_DOWN, nParam);
}

// PC 0x0054A250
void CPanelCustomStats::RefreshStatText()
{
    int nBody = m_pbBody.m_nCurValue;
    int nMind = m_pbMind.m_nCurValue;
    int nSpirit = m_pbSpirit.m_nCurValue;
    m_lblBodyScore.m_cText.m_cParams.SetText(CExoString(nBody));
    m_lblMindScore.m_cText.m_cParams.SetText(CExoString(nMind));
    m_lblSpiritScore.m_cText.m_cParams.SetText(CExoString(nSpirit));
    int nHealth = (int)((nBody + ABILITY_BASE) * ABILITY_POINTS);
    int nFocus = (int)((nMind + ABILITY_BASE) * ABILITY_POINTS);
    int nChi = (int)((nSpirit + ABILITY_BASE) * ABILITY_POINTS);
    m_lblHealthScore.m_cText.m_cParams.SetText(CExoString(nHealth));
    m_lblFocusScore.m_cText.m_cParams.SetText(CExoString(nFocus));
    m_lblChiScore.m_cText.m_cParams.SetText(CExoString(nChi));
    m_lblAvailPoints.m_cText.m_cParams.SetText(CExoString(m_nAvailablePoints));
}

// PC 0x0054A470
void CPanelCustomStats::AddAvailablePoints(int nPoints)
{
    if (m_nAvailablePoints + nPoints >= 0)
    {
        m_nAvailablePoints += nPoints;
        if (m_nAvailablePoints > 0)
        {
            if (m_btnAccept.m_cBorder.m_cParams.m_fHilightAlpha == 1.0f)
            {
                m_btnAccept.SetAlpha(0.5f);
            }
        }
        else if (m_btnAccept.m_cBorder.m_cParams.m_fHilightAlpha < 1.0f)
        {
            m_btnAccept.SetAlpha(1.0f);
        }
    }
}

// PC 0x0054A4D0
void CPanelCustomStats::SetCustomData(CCustomizeData* pCustomData)
{
    m_pCustomData = pCustomData;
    int nBody;
    int nMind;
    int nSpirit;
    if (pCustomData != NULL)
    {
        nBody = max(ABILITY_MIN, pCustomData->m_nBody);
        nMind = max(ABILITY_MIN, pCustomData->m_nMind);
        nSpirit = max(ABILITY_MIN, pCustomData->m_nSpirit);
    }
    else
    {
        nBody = ABILITY_MIN;
        nMind = ABILITY_MIN;
        nSpirit = ABILITY_MIN;
    }
    m_pbBody.SetCurValue(nBody, 0.0f);
    m_pbMind.SetCurValue(nMind, 0.0f);
    m_pbSpirit.SetCurValue(nSpirit, 0.0f);
    m_nAvailablePoints = ABILITY_TOTAL - nBody - nMind - nSpirit;
    AddAvailablePoints(0);
    RefreshStatText();
}

//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//

// PC 0x0054A570
void CPanelCustomStats::SetDescription(unsigned int nStrRef)
{
    m_lbStatDesc.ClearItems();
    CGuiLabel* pProto = m_lbStatDesc.m_pProtoItem->AsLabel();
    EXOASSERTMSG(pProto, "Custom Stats description has a bad prototype");
    CGuiLabel* pLabel = new CGuiLabel;
    pLabel->Initialize(pProto->m_cExtent, pProto);
    if (nStrRef == 0)
    {
        pLabel->m_cText.m_cParams.SetStrRef(STRREF_STATS_DESCRIPTION);
    }
    else
    {
        pLabel->m_cText.m_cParams.SetStrRef(nStrRef);
    }
    CGuiExtent cExtent = pLabel->m_cExtent;
    cExtent.m_nHeight = pLabel->m_cText.GetIdealHeight(-1);
    pLabel->SetExtent(cExtent);
    m_lbStatDesc.AddControls((CGuiControl**)&pLabel, 1, TRUE, FALSE, FALSE, TRUE);
    if (cExtent.m_nHeight > m_lbStatDesc.m_cExtent.m_nHeight)
    {
        m_lbStatDesc.SetItemsOversized(TRUE);
    }
    else
    {
        m_lbStatDesc.SetItemsOversized(FALSE);
    }
}

// PC 0x0054A6C0
void CPanelCustomStats::OnRStickUp(CGuiControl* pControl, long nParam)
{
    if (nParam == 1 || nParam == 3)
    {
        m_lbStatDesc.HandleInputEvent(GUIEVENT_UP, 1);
    }
}

// PC 0x0054A6F0
void CPanelCustomStats::OnRStickDown(CGuiControl* pControl, long nParam)
{
    if (nParam == -1 || nParam == -3)
    {
        m_lbStatDesc.HandleInputEvent(GUIEVENT_DOWN, 1);
    }
}

// PC 0x0054A720
CPanelCustomStats::~CPanelCustomStats()
{
    if (m_pManager->AsWarriorsManager()->GetModelView() != NULL)
    {
        m_pManager->AsWarriorsManager()->GetModelView()->RemoveParentPanel(this);
    }
}

// The body is the one of the character summary.
void CPanelCustomStats::PlaceModelView()
{
    CPanelModelView* pModelView = m_pManager->AsWarriorsManager()->GetModelView();
    if (pModelView->GetCurrentParent() == this)
    {
        pModelView->SetExtent(CGuiExtent(0, MODELVIEW_TOP, m_cExtent.m_nLeft, m_cExtent.m_nHeight));
    }
}

// The body is the one of the character summary.
void CPanelCustomStats::SetExtent(const CGuiExtent& cExtent)
{
    CGuiPanel::SetExtent(cExtent);
    PlaceModelView();
}

// PC 0x0054A990
void CPanelCustomStats::OnEnter(CGuiControl* pControl, long nParam)
{
    unsigned int nStrRef = 0;
    CGuiExtent cControl(0, -100, 25, 25);
    if (pControl == &m_btnBody)
    {
        nStrRef = STRREF_BODY_DESCRIPTION;
        cControl = m_btnBody.m_cExtent;
        SetDescription(nStrRef);
    }
    else if (pControl == &m_btnMind)
    {
        nStrRef = STRREF_MIND_DESCRIPTION;
        cControl = m_btnMind.m_cExtent;
        SetDescription(nStrRef);
    }
    else if (pControl == &m_btnSpirit)
    {
        nStrRef = STRREF_SPIRIT_DESCRIPTION;
        cControl = m_btnSpirit.m_cExtent;
        SetDescription(nStrRef);
    }
    CGuiExtent cArrow = m_btnArrowLeft.m_cExtent;
    int nMiddle = cControl.m_nTop + (cControl.m_nHeight >> 1);
    cArrow.m_nTop = nMiddle - (cArrow.m_nHeight >> 1);
    cArrow.m_nLeft = cControl.m_nLeft - cArrow.m_nWidth;
    m_btnArrowLeft.SetExtent(cArrow);
    cArrow = m_btnArrowRight.m_cExtent;
    cArrow.m_nTop = nMiddle - (cArrow.m_nHeight >> 1);
    cArrow.m_nLeft = cControl.m_nLeft + cControl.m_nWidth;
    m_btnArrowRight.SetExtent(cArrow);
    if (nStrRef != 0)
    {
        m_pManager->AsWarriorsManager()->SetHelpBarText(STRREF_HELP_ABILITY);
    }
    else if (pControl == &m_btnAccept)
    {
        if (m_nAvailablePoints > 0)
        {
            m_pManager->AsWarriorsManager()->SetHelpBarText(STRREF_HELP_ASSIGN_POINTS);
        }
        else
        {
            m_pManager->AsWarriorsManager()->SetHelpBarText(STRREF_HELP_ACCEPT);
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
}

// PC 0x0054AB20
void CPanelCustomStats::OnHelp(CGuiControl* pControl, long nParam)
{
    if (nParam == 1 || nParam == (long)&CGuiManager::m_MouseInfo)
    {
        SetDescription(0);
    }
}

// PC 0x0054AB40
void CPanelCustomStats::SetupProgressBars()
{
    m_pbBody.SetCurValue(ABILITY_MIN, 0.0f);
    m_pbMind.SetCurValue(ABILITY_MIN, 0.0f);
    m_pbSpirit.SetCurValue(ABILITY_MIN, 0.0f);
    m_pbBody.SetMaxValue(ABILITY_MAX);
    m_pbMind.SetMaxValue(ABILITY_MAX);
    m_pbSpirit.SetMaxValue(ABILITY_MAX);
    RefreshStatText();
}

// PC 0x0054ABA0
BOOL CPanelCustomStats::MoveStat(int nPoints)
{
    if (nPoints > 0 && m_nAvailablePoints < nPoints)
    {
        return FALSE;
    }
    if (m_pActiveControl == &m_btnBody)
    {
        int nValue = m_pbBody.m_nCurValue + nPoints;
        if (nValue > m_pbBody.m_nMaxValue || nValue < ABILITY_MIN)
        {
            return FALSE;
        }
        m_pbBody.SetCurValue(nValue, ABILITY_BAR_TIME);
    }
    else if (m_pActiveControl == &m_btnMind)
    {
        int nValue = m_pbMind.m_nCurValue + nPoints;
        if (nValue > m_pbMind.m_nMaxValue || nValue < ABILITY_MIN)
        {
            return FALSE;
        }
        m_pbMind.SetCurValue(nValue, ABILITY_BAR_TIME);
    }
    else if (m_pActiveControl == &m_btnSpirit)
    {
        int nValue = m_pbSpirit.m_nCurValue + nPoints;
        if (nValue > m_pbSpirit.m_nMaxValue || nValue < ABILITY_MIN)
        {
            return FALSE;
        }
        m_pbSpirit.SetCurValue(nValue, ABILITY_BAR_TIME);
    }
    else
    {
        return FALSE;
    }
    AddAvailablePoints(-nPoints);
    RefreshStatText();
    return TRUE;
}

// PC 0x0054AC60
void CPanelCustomStats::OnBackAccept(CGuiControl* pControl, long nParam)
{
    if (m_pCustomData != NULL)
    {
        m_pCustomData->Reset();
    }
    m_pManager->AsWarriorsManager()->DeletePanel(PANEL_CONFIRMATION);
    m_pManager->AsWarriorsManager()->DeletePanel(PANEL_CUSTOM_STATS);
    if (m_pManager->AsWarriorsManager()->GetPanel(PANEL_CHARACTER_SELECT) != NULL)
    {
        m_pManager->AsWarriorsManager()->GetCharacterSelect()->UseCustomData();
    }
}

// PC 0x0054ACF0
void CPanelCustomStats::OnB(CGuiControl* pControl, long nParam)
{
    if (nParam == 1 || nParam == (long)&CGuiManager::m_MouseInfo)
    {
        OnBackAccept(NULL, 1);
    }
}

// PC 0x0054AD20
void CPanelCustomStats::OnLeft(CGuiControl* pControl, long nParam)
{
    if (nParam == -1)
    {
        MoveStat(-1);
    }
}

// PC 0x0054AD40
void CPanelCustomStats::OnRight(CGuiControl* pControl, long nParam)
{
    if (nParam == 1)
    {
        if (MoveStat(1))
        {
            CPanelModelView* pModelView = m_pManager->AsWarriorsManager()->GetModelView();
            if (pModelView != NULL)
            {
                if (m_pActiveControl == &m_btnBody)
                {
                    pModelView->SetAnimation(CPanelModelView::CUSTOM_MODEL_ANIMATION_BODY);
                }
                else if (m_pActiveControl == &m_btnMind)
                {
                    pModelView->SetAnimation(CPanelModelView::CUSTOM_MODEL_ANIMATION_MIND);
                }
                else if (m_pActiveControl == &m_btnSpirit)
                {
                    pModelView->SetAnimation(CPanelModelView::CUSTOM_MODEL_ANIMATION_SPIRIT);
                }
            }
        }
    }
}

// PC 0x0054AE60
void CPanelCustomStats::OnMouseWheel(CGuiControl* pControl, long nParam)
{
    if (pControl != &m_lbStatDesc)
    {
        if (((CGuiMouseInfo*)nParam)->m_nWheel > 0)
        {
            OnRight(pControl, 1);
        }
        else
        {
            MoveStat(-1);
        }
    }
}

// PC 0x0054AEA0
void CPanelCustomStats::OnArrowClick(CGuiControl* pControl, long nParam)
{
    if (pControl == &m_btnArrowLeft)
    {
        MoveStat(-1);
    }
    else if (pControl == &m_btnArrowRight)
    {
        OnRight(m_pActiveControl, 1);
    }
}

// PC 0x0054AEE0
CPanelCustomStats::CPanelCustomStats(CManagerWarriors* pManager)
    : CGuiPanel(pManager), m_nReserved212(0), m_nAvailablePoints(ABILITY_TOTAL - 3 * ABILITY_MIN)
{

    m_pCustomData = NULL;
    CTlkTable* pTlkTable = g_pAppBase->m_pTlkTable;
    m_sAvailablePoints = pTlkTable->GetSimpleString(STRREF_AVAILABLE_POINTS, TRUE, FALSE);

    StartLoadFromLayout("lti_customstats");
    InitControl(m_btnAccept, "ButtonAccept", TRUE);
    InitControl(m_btnBack, "ButtonBack", TRUE);
    InitControl(m_btnHelp, "ButtonHelp", TRUE);
    InitControl(m_btnArrowLeft, "ArrowLeft", TRUE);
    InitControl(m_btnArrowRight, "ArrowRight", TRUE);
    m_btnAccept.AddEvent(GUIEVENT_ACTIVATE, this, (PFNGUIEVENT)&CPanelCustomStats::OnA);
    m_btnAccept.AddEvent(GUIEVENT_SELECT, this, (PFNGUIEVENT)&CPanelCustomStats::OnA);
    m_btnAccept.AddEvent(GUIEVENT_ACTIVE_ON, this, (PFNGUIEVENT)&CPanelCustomStats::OnEnter);
    m_btnBack.AddEvent(GUIEVENT_ACTIVATE, this, (PFNGUIEVENT)&CPanelCustomStats::OnB);
    m_btnBack.AddEvent(GUIEVENT_SELECT, this, (PFNGUIEVENT)&CPanelCustomStats::OnB);
    m_btnBack.AddEvent(GUIEVENT_ACTIVE_ON, this, (PFNGUIEVENT)&CPanelCustomStats::OnEnter);
    m_btnHelp.AddEvent(GUIEVENT_ACTIVATE, this, (PFNGUIEVENT)&CPanelCustomStats::OnHelp);
    m_btnHelp.AddEvent(GUIEVENT_SELECT, this, (PFNGUIEVENT)&CPanelCustomStats::OnHelp);
    m_btnHelp.AddEvent(GUIEVENT_ACTIVE_ON, this, (PFNGUIEVENT)&CPanelCustomStats::OnEnter);
    InitControl(m_lblTitle, "lTitle", TRUE);
    InitControl(m_lblInstructions, "lInstructions", TRUE);
    InitControl(m_lbStatDesc, "lbStatDesc", TRUE);
    InitControl(m_lblBody, "lBody", TRUE);
    InitControl(m_lblBodyScore, "lBodyScore", TRUE);
    InitControl(m_lblHealth, "lHealth", TRUE);
    InitControl(m_lblHealthScore, "lHealthScore", TRUE);
    InitControl(m_lblMind, "lMind", TRUE);
    InitControl(m_lblMindScore, "lMindScore", TRUE);
    InitControl(m_lblFocus, "lFocus", TRUE);
    InitControl(m_lblFocusScore, "lFocusScore", TRUE);
    InitControl(m_lblSpirit, "lSpirit", TRUE);
    InitControl(m_lblSpiritScore, "lSpiritScore", TRUE);
    InitControl(m_lblChi, "lChi", TRUE);
    InitControl(m_lblChiScore, "lChiScore", TRUE);
    InitControl(m_btnBody, "bBody", TRUE);
    InitControl(m_btnMind, "bMind", TRUE);
    InitControl(m_btnSpirit, "bSpirit", TRUE);
    InitControl(m_pbBody, "pbBody", TRUE);
    InitControl(m_pbMind, "pbMind", TRUE);
    InitControl(m_pbSpirit, "pbSpirit", TRUE);
    m_pbBody.m_cFill.m_cParams.m_bRoundTilesX = FALSE;
    m_pbMind.m_cFill.m_cParams.m_bRoundTilesX = FALSE;
    m_pbSpirit.m_cFill.m_cParams.m_bRoundTilesX = FALSE;
    InitControl(m_lblAvailable, "lAvailable", TRUE);
    InitControl(m_lblAvailPoints, "lAvailPoints", TRUE);
    m_pbBody.m_bIgnoreMouse = TRUE;
    m_pbBody.m_bMouseClicks = FALSE;
    m_pbBody.m_bHilightOnOver = FALSE;
    m_pbBody.m_bSelectable = FALSE;
    m_pbMind.m_bIgnoreMouse = TRUE;
    m_pbMind.m_bMouseClicks = FALSE;
    m_pbMind.m_bHilightOnOver = FALSE;
    m_pbMind.m_bSelectable = FALSE;
    m_pbSpirit.m_bIgnoreMouse = TRUE;
    m_pbSpirit.m_bMouseClicks = FALSE;
    m_pbSpirit.m_bHilightOnOver = FALSE;
    m_pbSpirit.m_bSelectable = FALSE;
    AddEvent(GUIEVENT_MOUSE_WHEEL, this, (PFNGUIEVENT)&CPanelCustomStats::OnMouseWheel);
    AddEvent(GUIEVENT_MOUSE_MIDDLE_DOWN, this, (PFNGUIEVENT)&CPanelCustomStats::OnB);
    AddEvent(GUIEVENT_BACK, this, (PFNGUIEVENT)&CPanelCustomStats::OnB);
    AddEvent(GUIEVENT_PAGE_UP, this, (PFNGUIEVENT)&CPanelCustomStats::OnPageUp);
    AddEvent(GUIEVENT_PAGE_DOWN, this, (PFNGUIEVENT)&CPanelCustomStats::OnPageDown);
    m_btnBody.m_bIgnoreMouse = FALSE;
    m_btnBody.m_bMouseClicks = TRUE;
    m_btnBody.m_bHilightOnOver = FALSE;
    m_btnBody.m_bSelectable = TRUE;
    m_btnMind.m_bIgnoreMouse = FALSE;
    m_btnMind.m_bMouseClicks = TRUE;
    m_btnMind.m_bHilightOnOver = FALSE;
    m_btnMind.m_bSelectable = TRUE;
    m_btnSpirit.m_bIgnoreMouse = FALSE;
    m_btnSpirit.m_bMouseClicks = TRUE;
    m_btnSpirit.m_bHilightOnOver = FALSE;
    m_btnSpirit.m_bSelectable = TRUE;
    m_btnArrowLeft.m_bHilightOnOver = FALSE;
    m_btnArrowLeft.AddEvent(GUIEVENT_SELECT, this, (PFNGUIEVENT)&CPanelCustomStats::OnArrowClick);
    m_btnArrowRight.m_bHilightOnOver = FALSE;
    m_btnArrowRight.AddEvent(GUIEVENT_SELECT, this, (PFNGUIEVENT)&CPanelCustomStats::OnArrowClick);
    AddEvent(GUIEVENT_LEFT, this, (PFNGUIEVENT)&CPanelCustomStats::OnLeft);
    AddEvent(GUIEVENT_RIGHT, this, (PFNGUIEVENT)&CPanelCustomStats::OnRight);
    m_btnBody.AddEvent(GUIEVENT_ACTIVE_ON, this, (PFNGUIEVENT)&CPanelCustomStats::OnEnter);
    m_btnMind.AddEvent(GUIEVENT_ACTIVE_ON, this, (PFNGUIEVENT)&CPanelCustomStats::OnEnter);
    m_btnSpirit.AddEvent(GUIEVENT_ACTIVE_ON, this, (PFNGUIEVENT)&CPanelCustomStats::OnEnter);
    AddEvent(GUIEVENT_RSTICK_UP, this, (PFNGUIEVENT)&CPanelCustomStats::OnRStickUp);
    AddEvent(GUIEVENT_RSTICK_DOWN, this, (PFNGUIEVENT)&CPanelCustomStats::OnRStickDown);
    StopLoadFromLayout();

    SetupProgressBars();
    PlaceSelectButtons();
    SetActiveControl(&m_btnBody, FALSE);
    CPanelModelView* pModelView = m_pManager->AsWarriorsManager()->GetModelView();
    if (pModelView == NULL)
    {
        m_pManager->AsWarriorsManager()->NewPanel(PANEL_MODEL_VIEW, 0);
        pModelView = m_pManager->AsWarriorsManager()->GetModelView();
    }
    pModelView->AddParentPanel(this);
    CGuiExtent cExtent = m_cExtent;
    CGuiPanel::SetExtent(cExtent);
    PlaceModelView();
    SetActiveControl(&m_btnBody, FALSE);
}

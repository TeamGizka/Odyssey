///////////////////////////////////////////////////////////////////////////////
//  cguimessagebox.cpp
//
//  The confirmation box: a text with an OK and a Cancel button.
///////////////////////////////////////////////////////////////////////////////

#include <windows.h>
#include "exobase.h"
#include "exotlktable.h"
#include "cguimanager.h"
#include "cpanelstylelevelup.h"
#include "cguimessagebox.h"
#include "cpanelmgspecialselect.h"
#include "cappbase.h"
#include "ccampaign.h"
#include "cplayercreature.h"
#include "ctrigger.h"
#include "../script/script.h"

// The widest the text of the box may be.
#define CONFIRMATION_MAX_TEXT_WIDTH     400

// PC 0x00533730
CPanelConfirmation::CPanelConfirmation(CManagerWarriors* pManager)
    : CGuiPanel(pManager)
{
    m_pGamePause = NULL;

    StartLoadFromLayout("lti_confirmation");
    InitControl(m_lblConfirmation, "LabelConfirmation", TRUE);
    InitControl(m_btnYes, "ButtonOk", TRUE);
    m_btnYes.AddEvent(GUIEVENT_ACTIVATE, this, (PFNGUIEVENT)&CPanelConfirmation::OnSelectButton);
    m_btnYes.AddEvent(GUIEVENT_MOUSE_CLICK, this, (PFNGUIEVENT)&CPanelConfirmation::OnSelectButton);
    m_btnYes.AddEvent(GUIEVENT_SELECT, this, (PFNGUIEVENT)&CPanelConfirmation::OnSelectButton);
    InitControl(m_btnNo, "ButtonCancel", TRUE);
    m_btnNo.AddEvent(GUIEVENT_ACTIVATE, this, (PFNGUIEVENT)&CPanelConfirmation::OnBackButton);
    m_btnNo.AddEvent(GUIEVENT_MOUSE_CLICK, this, (PFNGUIEVENT)&CPanelConfirmation::OnBackButton);
    m_btnNo.AddEvent(GUIEVENT_SELECT, this, (PFNGUIEVENT)&CPanelConfirmation::OnBackButton);
    StopLoadFromLayout();

    SetActiveControl(&m_btnNo, FALSE);
    m_bMGConfirmation = FALSE;
    m_pTransitionTrigger = NULL;
    CGuiManager::m_MouseInfo.ShowMouseCursor();
}

// PC 0x00533300
void CPanelConfirmation::OnSelectButton(CGuiControl* pControl, long nParam)
{
    if (nParam < -1 || nParam > 1 || nParam > 0)
    {
        if (pControl == &m_btnYes)
        {
            g_pAppBase->GetGuiManager()->DeletePanel(PANEL_CONFIRMATION);
            g_pAppBase->GetGuiManager()->DeletePanel(PANEL_STATIC);
            if (m_bMGConfirmation)
            {
                int anWeapons[10];
                if (g_pAppBase->GetCampaign()->GetPlayerCreature()->GetUnlockedSpecialWeapons(anWeapons) > 3)
                {
                    g_pAppBase->GetGuiManager()->NewPanel(PANEL_MG_SPECIAL_SELECT, 0);
                    CPanelMGSpecialSelect* pSelect = (CPanelMGSpecialSelect*)g_pAppBase->GetGuiManager()->GetPanel(PANEL_MG_SPECIAL_SELECT);
                    pSelect->SetMGData(m_nMGGroupId, m_sMGArea, m_sMGWaypoint, false, -1, false);
                }
                else
                {
                    g_pAppBase->GetCampaign()->ActivateMiniGame(m_nMGGroupId, m_sMGArea, m_sMGWaypoint, false, -1, false, anWeapons[0], anWeapons[1], anWeapons[2]);
                }
            }
        }
    }
}

// PC 0x00533420
void CPanelConfirmation::OnBackButton(CGuiControl* pControl, long nParam)
{
    bool bPressed = nParam < -1 || nParam > 1 || nParam > 0;
    if (bPressed && m_btnNo.GetEnabled())
    {
        g_pAppBase->GetGuiManager()->DeletePanel(PANEL_CONFIRMATION);
        g_pAppBase->GetGuiManager()->DeletePanel(PANEL_STATIC);
        if (m_cNoScript != "")
        {
            CExoString sScript(m_cNoScript.GetResRefStr());
            g_pAppBase->GetVirtualMachine()->RunScript(&sScript, 0xFFFFFFFF, FALSE);
        }
        else if (CTrigger* pTrigger = m_pTransitionTrigger)
        {
            pTrigger->m_nRandomEncounter = 0;
            m_pTransitionTrigger->OnEnterAreaTransition();
        }
        else
        {
            CCampaign* pCampaign = g_pAppBase->GetCampaign();
            if (pCampaign != NULL && !m_sMGArea.IsEmpty() && !m_sMGWaypoint.IsEmpty())
            {
                pCampaign->SetPendingNewArea(m_sMGArea.LowerCase(), m_sMGWaypoint.LowerCase());
            }
        }
    }
}

// PC 0x00533920
CPanelConfirmation::~CPanelConfirmation()
{
    if (m_pGamePause != NULL)
    {
        delete m_pGamePause;
    }
}

// PC 0x005339D0
void CPanelConfirmation::InitSize()
{
    CGuiText& cText = m_lblConfirmation.m_cText;
    int nLines = 0;
    int nWidth;
    do
    {
        nWidth = cText.GetIdealWidth(++nLines);
    }
    while (nWidth > CONFIRMATION_MAX_TEXT_WIDTH);

    CGuiExtent cLabel = m_lblConfirmation.m_cExtent;
    cLabel.m_nWidth = nWidth;
    m_lblConfirmation.SetExtent(cLabel);
    cLabel.m_nHeight = m_lblConfirmation.m_cText.GetIdealHeight(-1) + 10;
    cLabel.m_nWidth += 10;
    m_lblConfirmation.SetExtent(cLabel);

    CGuiExtent cPanel = m_cExtent;
    cPanel.m_nWidth = cLabel.m_nWidth + 40;
    int nYesWidth = m_btnYes.m_cExtent.m_nWidth;
    int nButtonsWidth = nYesWidth + 4 * m_pBackground->GetBorderDim();
    if (m_btnNo.GetEnabled())
    {
        nButtonsWidth += m_btnNo.m_cExtent.m_nWidth;
    }
    if (cPanel.m_nWidth <= nButtonsWidth)
    {
        cPanel.m_nWidth = nButtonsWidth;
    }
    SetExtent(cPanel);

    cLabel.m_nLeft = (cPanel.m_nWidth - cLabel.m_nWidth) / 2;
    m_lblConfirmation.SetExtent(cLabel);
    RecenterButtons();
    cPanel.m_nHeight = m_btnYes.m_cExtent.m_nTop + m_btnYes.m_cExtent.m_nHeight + 20;
    SetExtent(cPanel);
    CenterPanel();
}

// PC 0x00533670
void CPanelConfirmation::RecenterButtons()
{
    CGuiExtent cYes = m_btnYes.m_cExtent;
    CGuiExtent cNo = m_btnNo.m_cExtent;
    cYes.m_nTop = m_lblConfirmation.m_cExtent.m_nTop + m_lblConfirmation.m_cExtent.m_nHeight + 10;
    cNo.m_nTop = cYes.m_nTop;
    if (m_btnNo.GetEnabled())
    {
        int nGap = (m_cExtent.m_nWidth - cYes.m_nWidth - cNo.m_nWidth) / 3;
        cYes.m_nLeft = nGap;
        cNo.m_nLeft = cYes.m_nWidth + 2 * nGap;
    }
    else
    {
        cYes.m_nLeft = (m_cExtent.m_nWidth - cYes.m_nWidth) / 2;
    }
    m_btnYes.SetExtent(cYes);
    m_btnNo.SetExtent(cNo);
}

// PC 0x00533B10
void CPanelConfirmation::SetTextLabel(unsigned int nStrRef)
{
    m_lblConfirmation.m_cText.m_cParams.SetStrRef(nStrRef);
    InitSize();
    STR_RES strRes;
    g_pExoBase->GetTlkTable()->Fetch(nStrRef, strRes, 0, TRUE, TRUE);
}

// PC 0x00533BA0
void CPanelConfirmation::SetTextLabel(CExoString sText)
{
    m_lblConfirmation.m_cText.m_cParams.SetText(sText);
    InitSize();
}

// PC 0x00533C00
void CPanelConfirmation::HideCancelButton(BOOL bHide)
{
    if (bHide == m_btnNo.GetEnabled())
    {
        if (bHide)
        {
            m_btnNo.SetEnabledFlag(FALSE);
            if (m_pActiveControl == &m_btnNo)
            {
                SetActiveControl(&m_btnYes, FALSE);
            }
        }
        else
        {
            m_btnNo.SetEnabledFlag(TRUE);
        }
        RecenterButtons();
    }
}

// PC 0x00533610
void CPanelConfirmation::DoAutoPause()
{
    if (m_pGamePause == NULL)
    {
        m_pGamePause = new CGamePause();
    }
}

// PC 0x00533C80
void CManagerWarriors::NewStyleLevelUp(CStyleDescriptorSimple* pStyle)
{
    m_pPanel112 = new CPanelStyleLevelUp(this, pStyle);
    AddPanel(m_pPanel112, TRUE, TRUE);
    CGuiPanel* pPanel = m_pPanel112;
    pPanel->m_bWantsInput = TRUE;
    pPanel->SetVisible(pPanel->m_bVisible);
}

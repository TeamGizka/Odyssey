///////////////////////////////////////////////////////////////////////////////
//  cpanelhenchmanmode.cpp
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//  The list of the ways the henchman can fight.
///////////////////////////////////////////////////////////////////////////////

#include "exobase.h"
#include "cguimanager.h"
#include "cpanelhenchmanmode.h"
#include "cappbase.h"
#include "ccampaign.h"
#include "cplayercreature.h"
#include "crules.h"
#include "exo2da.h"
#include "../Aurora/aurgui.h"

#define HENCHMEN_MODES_TITLE        7
#define HENCHMAN_NUM_MODES          2

// PC 0x00552420
CPanelHenchmanMode::CPanelHenchmanMode(CManagerWarriors* pManager)
    : CGuiPanel(pManager)
{
    StartLoadFromLayout("henchmode");
    InitControl(m_lbModes, "lbModes", TRUE);
    InitControl(m_lblOk, "lOk", TRUE);
    InitControl(m_lblOkText, "lOkText", TRUE);
    InitControl(m_lblCancel, "lCancel", TRUE);
    InitControl(m_lblCancelText, "lCancelText", TRUE);
    InitControl(m_lblTitle, "lTitle", TRUE);
    AddEvent(GUIEVENT_ACTIVATE, this, (PFNGUIEVENT)&CPanelHenchmanMode::OnOk);
    AddEvent(GUIEVENT_BACK, this, (PFNGUIEVENT)&CPanelHenchmanMode::OnCancel);
    AddEvent(GUIEVENT_MOUSE_DOWN, this, (PFNGUIEVENT)&CPanelHenchmanMode::OnOk);
    AddEvent(GUIEVENT_MOUSE_MIDDLE_DOWN, this, (PFNGUIEVENT)&CPanelHenchmanMode::OnCancel);
    StopLoadFromLayout();
    SetActiveControl(&m_lbModes, FALSE);
}

void CPanelHenchmanMode::OnOk(CGuiControl* pControl, long nParam)
{
    m_pManager->AsWarriorsManager()->DeletePanel(PANEL_HENCHMAN_MODE);
}

// PC 0x00552400
void CPanelHenchmanMode::OnCancel(CGuiControl* pControl, long nParam)
{
    m_pManager->AsWarriorsManager()->DeletePanel(PANEL_HENCHMAN_MODE);
}

// Dead code: not in the PC executable
void CPanelHenchmanMode::Shutdown()
{
    m_pManager->AsWarriorsManager()->DeletePanel(PANEL_HENCHMAN_MODE);
}

// Dead code: not in the PC executable
void CPanelHenchmanMode::SetHenchman(int nHenchman)
{
    CPlayerCreature* pPlayer = g_pAppBase->GetCampaign()->GetPlayerCreature();
    EXOASSERT(pPlayer != NULL);
    C2DA* pModes = g_pRules->Get2DArrays()->Get2DA(TWODA_HENCHMENAIDATA);
    EXOASSERT(pModes != NULL);
    int nCurrentMode = pPlayer->GetHenchmanCombatMode(nHenchman);
    CGuiLabelHilight* pProto = m_lbModes.GetProtoItem()->AsLabelHilight();
    CExoArrayList<CGuiControl*> lControls;
    int nSelected = -1;

    for (int nMode = 0; nMode < HENCHMAN_NUM_MODES; nMode++)
    {
        if (pPlayer->IsValidCombatMode(nHenchman, nMode))
        {
            if (nMode == nCurrentMode)
            {
                nSelected = lControls.GetSize();
            }
            int nTitle = pModes->GetINTEntry(nMode, HENCHMEN_MODES_TITLE);
            CGuiLabelHilight* pLabel = new CGuiLabelHilight;
            pLabel->Initialize(pProto->m_cExtent, pProto);
            pLabel->m_cText.m_cParams.SetStrRef(nTitle);
            pLabel->SetUserData(nMode);
            CGuiExtent cExtent = pLabel->m_cExtent;
            cExtent.m_nHeight = pLabel->m_cText.GetIdealHeight();
            pLabel->SetExtent(cExtent);
            lControls.Add(pLabel);
        }
    }
    m_lbModes.AddControls(lControls, TRUE, FALSE, FALSE, TRUE);
    if (nSelected >= 0)
    {
        m_lbModes.SetSelectedControl(nSelected, FALSE);
    }
}

void CPanelHenchmanMode::ResizeToIdeal()
{
    int nHeight = 0;
    int nItems = m_lbModes.GetNumItems();
    for (int nItem = 0; nItem < nItems; nItem++)
    {
        nHeight += m_lbModes.GetControl(nItem)->m_cExtent.m_nHeight;
    }
    int nDelta = nHeight - m_lbModes.m_cExtent.m_nHeight;

    CGuiExtent cPanelExtent = m_cExtent;
    cPanelExtent.m_nHeight += nDelta;
    cPanelExtent.m_nLeft = (GUI_SCREEN_WIDTH - cPanelExtent.m_nWidth) >> 1;
    cPanelExtent.m_nTop = (GUI_SCREEN_HEIGHT - cPanelExtent.m_nHeight) >> 1;
    SetExtent(cPanelExtent);

    CGuiExtent cListExtent = m_lbModes.m_cExtent;
    cListExtent.m_nHeight = nHeight;
    m_lbModes.SetExtent(cListExtent);

    CGuiExtent cExtent = m_lblOk.m_cExtent;
    cExtent.m_nTop += nDelta;
    m_lblOk.SetExtent(cExtent);
    m_lblOk.m_bVisible = FALSE;

    cExtent = m_lblOkText.m_cExtent;
    cExtent.m_nTop += nDelta;
    m_lblOkText.m_cText.m_pString->SetString("LMB Ok");
    cExtent.m_nWidth += cExtent.m_nLeft - m_lblOk.m_cExtent.m_nLeft;
    cExtent.m_nLeft = m_lblOk.m_cExtent.m_nLeft;
    m_lblOkText.SetExtent(cExtent);

    cExtent = m_lblCancel.m_cExtent;
    cExtent.m_nTop += nDelta;
    m_lblCancel.SetExtent(cExtent);
    m_lblCancel.m_bVisible = FALSE;

    cExtent = m_lblCancelText.m_cExtent;
    cExtent.m_nTop += nDelta;
    m_lblCancelText.m_cText.m_pString->SetString("RMB Cancel");
    cExtent.m_nWidth += cExtent.m_nLeft - m_lblCancel.m_cExtent.m_nLeft;
    cExtent.m_nLeft = m_lblCancel.m_cExtent.m_nLeft;
    m_lblCancelText.SetExtent(cExtent);
}

void CPanelHenchmanMode::AddEventOk(int nEvent, CGuiObject* pObject, PFNGUIEVENT pfnEvent)
{
    AddEvent(nEvent, pObject, pfnEvent);
}

int CPanelHenchmanMode::GetSelectedMode()
{
    CGuiControl* pControl = m_lbModes.GetSelectedControl();
    if (pControl != NULL)
    {
        return pControl->GetUserData();
    }
    return -1;
}

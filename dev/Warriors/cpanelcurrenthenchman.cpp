///////////////////////////////////////////////////////////////////////////////
//  cpanelcurrenthenchman.cpp
//
//  The panel of the selected henchman
///////////////////////////////////////////////////////////////////////////////

#include "cpanelcurrenthenchman.h"

#include "cappbase.h"
#include "ccampaign.h"
#include "cguimanager.h"
#include "cplayercreature.h"

#define HENCHMAN_NONE   255

// PC 0x005499E0
CPanelCurrentSelectedHenchman::CPanelCurrentSelectedHenchman(CManagerWarriors* pManager)
    : CGuiPanel(pManager)
{
    StartLoadFromLayout("lti_curselhench");
    InitControl(m_lblCurSelHench, "LabelCurSelHench", TRUE);
    InitControl(m_lblBack, "LabelBack", TRUE);
    InitControl(m_pbHealth, "PBHealth", TRUE);
    m_pbHealth.m_cFill.m_cParams.m_bRoundTilesX = FALSE;
    InitControl(m_lblDead, "lDead", TRUE);
    m_lblDead.SetExtent(m_lblCurSelHench.m_cExtent);
    InitControl(m_lbStatus, "lbStatus", TRUE);
    StopLoadFromLayout();
    {
        CExoString sText("");
        CGuiLabel* pLabel = m_lblCurSelHench.AsLabel();
        pLabel->m_cText.m_cParams.SetText(sText);
    }
    m_cEventScheduler.AddEventFade(1.0f, 0.0f, 1.0f, 0.0f, 0.0f, GUI_EVENT_TYPE_REPLACE);
    m_lblDead.SetEnabledFlag(FALSE);
}

// PC 0x00549760
void CPanelCurrentSelectedHenchman::SetCurrentSelectedHenchman(unsigned char nHenchman, unsigned char nSubtype)
{
    CExoString sResRef;
    if (nHenchman != HENCHMAN_NONE)
    {
        sResRef = g_pAppBase->GetCampaign()->GetPlayerCreature()->GetHenchmanBaseResref(nHenchman);
        m_cEventScheduler.AddEventFade(1.0f, 0.0f, 1.0f, 0.0f, 0.0f, GUI_EVENT_TYPE_REPLACE);
        if (sResRef.GetLength() > 0)
        {
            m_cEventScheduler.AddEventFade(0.0f, 1.0f, 0.025f, 2.0f, 1.0f, GUI_EVENT_TYPE_APPEND);
        }
        CPlayerCreature* pPlayer = g_pAppBase->GetCampaign()->GetPlayerCreature();
        if (pPlayer == NULL)
        {
            SetVisible(FALSE);
            return;
        }
        CResRef cPortrait = pPlayer->GetHenchmanPortrait(nHenchman, nSubtype);
        m_lblCurSelHench.m_cBorder.SetFillImage(cPortrait);
        return;
    }
    m_cEventScheduler.AddEventFade(GetAlpha(), 0.0f, 0.025f, 2.0f, 1.0f, GUI_EVENT_TYPE_REPLACE);
    sResRef = "";
}

// PC 0x005498F0
void CPanelCurrentSelectedHenchman::Update(float fElapsed)
{
    CGuiPanel::Update(fElapsed);
    CObjectId oidHenchman = g_pAppBase->GetCampaign()->GetPlayerCreature()->GetCurrentHenchmenObjectId();
    if (oidHenchman != CObjectId::INVALID_OID)
    {
        CCreature* pHenchman = g_pAppBase->GetCampaign()->GetCreature(oidHenchman);
        if (pHenchman != NULL)
        {
            int nMaxHealth = pHenchman->GetHealthBase();
            m_pbHealth.SetMaxValue(nMaxHealth);
            m_pbHealth.SetCurValue((int)pHenchman->m_fHealth, 0.0f);
            m_lblDead.SetEnabledFlag((int)pHenchman->m_fHealth <= 0);
        }
    }
}

void CPanelCurrentSelectedHenchman::Draw(float fElapsed)
{
    CGuiPanel::Draw(fElapsed);
}

// PC 0x00549E90
void CPanelCurrentSelectedHenchman::SetHenchmanStatus(unsigned long nStatus, BOOL bAdd)
{
    CExoArrayList<unsigned long> lStatuses;
    int nCount = m_lbStatus.GetNumItems();
    lStatuses.SetSize(nCount);
    int nFound = -1;
    for (int nItem = 0; nItem < nCount; nItem++)
    {
        CGuiLabel* pLabel = m_lbStatus.GetControl(nItem)->AsLabel();
        unsigned long nStrRef = pLabel->m_cText.m_cParams.m_nStrRef;
        lStatuses[nItem] = nStrRef;
        if (lStatuses[nItem] == nStatus)
        {
            nFound = nItem;
        }
    }
    if (bAdd)
    {
        if (nFound >= 0)
        {
            return;
        }
        lStatuses.Add(nStatus);
    }
    else
    {
        if (nFound < 0)
        {
            return;
        }
        lStatuses.DelIndex(nFound);
    }
    RebuildStatusList(lStatuses);
}

// PC 0x00549CF0
void CPanelCurrentSelectedHenchman::RebuildStatusList(CExoArrayList<unsigned long>& lStatuses)
{
    m_lbStatus.ClearItems();
    CGuiLabel* pProto = m_lbStatus.m_pProtoItem->AsLabel();
    CExoArrayList<CGuiControl*> lControls;
    lControls.SetSize(lStatuses.GetSize());
    int nCount = lStatuses.GetSize();
    for (int nStatus = 0; nStatus < nCount; nStatus++)
    {
        CGuiLabel* pLabel = new CGuiLabel;
        pLabel->Initialize(pProto->m_cExtent, pProto);
        pLabel->m_cText.m_cParams.SetStrRef(lStatuses[nStatus]);
        lControls[nStatus] = pLabel;
        CGuiExtent cExtent = pLabel->m_cExtent;
        cExtent.m_nHeight = pLabel->m_cText.GetIdealHeight(-1);
        pLabel->SetExtent(cExtent);
    }
    m_lbStatus.AddControls(lControls, TRUE, FALSE, FALSE, TRUE);
}

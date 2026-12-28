///////////////////////////////////////////////////////////////////////////////
//  cpanelstyleinfo.cpp
//
//  The page that describes one style.
///////////////////////////////////////////////////////////////////////////////

#include "exobase.h"
#include "cpanelstyleinfo.h"
#include "cguimanager.h"
#include "cappbase.h"
#include "ccombat.h"
#include "ccombatstyles.h"

// PC 0x00586BF0
CPanelStyleInfo::CPanelStyleInfo(CManagerWarriors* pManager)
    : CGuiPanel(pManager)
{
    StartLoadFromLayout("styleinfo");
    InitControl(m_lblName, "lStyleName", TRUE);
    InitControl(m_lblStyleName, "lStyleName", TRUE);
    InitControl(m_lbDesc, "LBDesc", TRUE);
    InitControl(m_lblPower, "LabelPower", TRUE);
    InitControl(m_lblSpeed, "LabelSpeed", TRUE);
    InitControl(m_lblDamage, "LabelDamage", TRUE);
    InitControl(m_lblMagic, "LabelMagic", TRUE);
    InitControl(m_lblButtonB, "LabelButtonB", TRUE);
    InitControl(m_lblButtonBText, "LabelButtonBText", TRUE);
    AddEvent(GUIEVENT_BACK, this, (PFNGUIEVENT)&CPanelStyleInfo::OnB);
    AddEvent(GUIEVENT_RSTICK_DOWN, this, (PFNGUIEVENT)&CPanelStyleInfo::OnRStick);
    AddEvent(GUIEVENT_RSTICK_UP, this, (PFNGUIEVENT)&CPanelStyleInfo::OnRStick);
    StopLoadFromLayout();
    CGuiPanel::SetActiveControl(&m_lblButtonB, FALSE);
}

// PC 0x00586B50
void CPanelStyleInfo::OnB(CGuiControl* pControl, long nParam)
{
    m_pManager->AsWarriorsManager()->HideStyleInfoPanel();
    m_pManager->AsWarriorsManager()->DeletePanel(PANEL_STYLE_INFO);
}

// PC 0x00586B90
void CPanelStyleInfo::OnRStick(CGuiControl* pControl, long nParam)
{
    if (nParam == 1 || nParam == 3)
    {
        m_lbDesc.HandleInputEvent(GUIEVENT_UP, 1);
    }
    else if (nParam == -1 || nParam == -3)
    {
        m_lbDesc.HandleInputEvent(GUIEVENT_DOWN, 1);
    }
}

void CPanelStyleInfo::SetStyle(int nStyle)
{
    CStyleGroup* pGroup = g_pAppBase->GetCombat()->GetStyleGroup(nStyle);
    unsigned int nDescription = pGroup->m_nDescriptionStrRef;
    m_lblStyleName.m_cText.m_cParams.SetStrRef(pGroup->m_nNameStrRef);

    m_lbDesc.ClearItems();
    CGuiLabel* pProto = (CGuiLabel*)m_lbDesc.GetProtoItem();
    CGuiExtent cExtent = pProto->m_cExtent;
    CGuiLabel* pLabel = new CGuiLabel;
    CGuiControl* pControl = pLabel;
    pLabel->Initialize(cExtent, pProto);
    pLabel->m_cText.m_cParams.SetStrRef(nDescription);
    cExtent.m_nHeight = pLabel->m_cText.GetIdealHeight(-1);
    pLabel->SetExtent(cExtent);
    m_lbDesc.AddControls(&pControl, 1, TRUE, FALSE, FALSE, TRUE);
    m_lbDesc.m_bItemsOversized = cExtent.m_nHeight > m_lbDesc.m_cExtent.m_nHeight;
}

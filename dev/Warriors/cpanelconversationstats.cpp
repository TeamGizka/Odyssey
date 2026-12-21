///////////////////////////////////////////////////////////////////////////////
//  cpanelconversationstats.cpp
//
//  The three conversation skills of the player and the attributes they come from.
///////////////////////////////////////////////////////////////////////////////

#include "exobase.h"
#include "cguimanager.h"
#include "cpanelconversationstats.h"
#include "cappbase.h"
#include "ccampaign.h"
#include "cplayercreature.h"

// PC 0x00548C90
void CPanelConversationStats::OnB(CGuiControl* pControl, long nParam)
{
    if (nParam < -1 || nParam > 1 || nParam > 0)
    {
        m_pManager->AsWarriorsManager()->DeletePanel(PANEL_CONVERSATION_STATS);
    }
}

// PC 0x00548CC0
void CPanelConversationStats::InitStats()
{
    int nCharm = 0;
    int nIntuition = 0;
    int nIntimidate = 0;
    int nBody = 0;
    int nMind = 0;
    int nSpirit = 0;
    CPlayerCreature* pPlayer = g_pAppBase->GetCampaign()->GetPlayerCreature();
    if (pPlayer != NULL)
    {
        nCharm = pPlayer->GetCharm();
        nIntuition = pPlayer->GetIntuition();
        nIntimidate = pPlayer->GetIntimidate();
        nBody = pPlayer->GetBody();
        nMind = pPlayer->GetMind();
        nSpirit = pPlayer->GetSpirit();
    }
    m_lblNumCharm.m_cText.m_cParams.SetText(CExoString(nCharm));
    m_lblCharm1Score.m_cText.m_cParams.SetText(CExoString(nBody));
    m_lblCharm2Score.m_cText.m_cParams.SetText(CExoString(nMind));
    m_lblNumIntui.m_cText.m_cParams.SetText(CExoString(nIntuition));
    m_lblIntui1Score.m_cText.m_cParams.SetText(CExoString(nSpirit));
    m_lblIntui2Score.m_cText.m_cParams.SetText(CExoString(nMind));
    m_lblNumIntim.m_cText.m_cParams.SetText(CExoString(nIntimidate));
    m_lblIntimi1Score.m_cText.m_cParams.SetText(CExoString(nSpirit));
    m_lblIntimi2Score.m_cText.m_cParams.SetText(CExoString(nBody));
}

// PC 0x00548F20
CPanelConversationStats::CPanelConversationStats(CManagerWarriors* pManager)
    : CGuiPanel(pManager)
{
    StartLoadFromLayout("lti_convstats");
    InitControl(m_lblTitle, "lTitle", TRUE);
    InitControl(m_lblBackground, "lBackground", TRUE);
    InitControl(m_lblIntimidate, "lIntimidate", TRUE);
    InitControl(m_lblNumIntim, "lNumIntim", TRUE);
    InitControl(m_lblIntimi1, "lIntimi1", TRUE);
    InitControl(m_lblIntimi1Score, "lIntimi1Score", TRUE);
    InitControl(m_lblIntimi2, "lIntimi2", TRUE);
    InitControl(m_lblIntimi2Score, "lIntimi2Score", TRUE);
    InitControl(m_lblIntuition, "lIntuition", TRUE);
    InitControl(m_lblNumIntui, "lNumIntui", TRUE);
    InitControl(m_lblIntui1, "lIntui1", TRUE);
    InitControl(m_lblIntui1Score, "lIntui1Score", TRUE);
    InitControl(m_lblIntui2, "lIntui2", TRUE);
    InitControl(m_lblIntui2Score, "lIntui2Score", TRUE);
    InitControl(m_lblCharm, "lCharm", TRUE);
    InitControl(m_lblNumCharm, "lNumCharm", TRUE);
    InitControl(m_lblCharm1, "lCharm1", TRUE);
    InitControl(m_lblCharm1Score, "lCharm1Score", TRUE);
    InitControl(m_lblCharm2, "lCharm2", TRUE);
    InitControl(m_lblCharm2Score, "lCharm2Score", TRUE);
    InitControl(m_btnClose, "ButtonClose", TRUE);
    m_btnClose.AddEvent(GUIEVENT_ACTIVATE, this, (PFNGUIEVENT)&CPanelConversationStats::OnB);
    m_btnClose.AddEvent(GUIEVENT_SELECT, this, (PFNGUIEVENT)&CPanelConversationStats::OnB);
    AddEvent(GUIEVENT_BACK, this, (PFNGUIEVENT)&CPanelConversationStats::OnB);
    AddEvent(GUIEVENT_MOUSE_MIDDLE_DOWN, this, (PFNGUIEVENT)&CPanelConversationStats::OnB);
    SetActiveControl(&m_btnClose, FALSE);
    StopLoadFromLayout();
    InitStats();
}

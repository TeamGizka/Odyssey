///////////////////////////////////////////////////////////////////////////////
//  mgdeath.cpp
//
//  The choice after a lost mini game.
///////////////////////////////////////////////////////////////////////////////

#include "exobase.h"
#include "../Math3D/math3d.h"
#include "cguimanager.h"
#include "mgdeath.h"
#include "cappbase.h"
#include "ccampaign.h"
#include "../minigame/cminigame.h"

// The two buttons stand side by side in the middle of the panel
#define MGDEATH_PANEL_WIDTH     628
#define MGDEATH_BUTTON_MARGIN   14
#define MGDEATH_BUTTON_SPACE    12
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//

// PC 0x00590A10
void CPanelMGDeath::OnRetry(CGuiControl* pControl, long nParam)
{
    if (g_pAppBase->GetCampaign()->m_pMiniGame)
        g_pAppBase->GetCampaign()->m_pMiniGame->Restart();
    else
        g_pExoBase->GetExoDebug()->Warning(__LINE__, __FILE__, "CPanelMGDeath::OnRetry(): There's no active minigame.");
}

//
//
//
//
//
//
//
//
// PC 0x00590A50
void CPanelMGDeath::OnReturn(CGuiControl* pControl, long nParam)
{
    if (g_pAppBase->GetCampaign()->m_pMiniGame)
        g_pAppBase->GetCampaign()->m_pMiniGame->Stop();
    else
        g_pExoBase->GetExoDebug()->Warning(__LINE__, __FILE__, "CPanelMGDeath::OnReturn(): There's no active minigame.");
}

// PC 0x00590A90
CPanelMGDeath::CPanelMGDeath(CManagerWarriors* pManager)
    : CGuiPanel(pManager)
{
    StartLoadFromLayout("lti_mgdeath");
    InitControl(m_lblDeath, "LabelDeath", TRUE);
    InitControl(m_btnRetry, "ButtonRetry", TRUE);
    InitControl(m_btnReturn, "ButtonReturn", TRUE);

    int nRetryWidth = m_btnRetry.m_cText.GetIdealWidth(TRUE) + MGDEATH_BUTTON_MARGIN;
    int nReturnWidth = m_btnReturn.m_cText.GetIdealWidth(TRUE) + MGDEATH_BUTTON_MARGIN;
    int nLeft = (MGDEATH_PANEL_WIDTH - nReturnWidth - nRetryWidth) / 2;
    CGuiExtent cRetry = m_btnRetry.m_cExtent;
    CGuiExtent cReturn = m_btnReturn.m_cExtent;
    cRetry.m_nLeft = nLeft;
    cRetry.m_nWidth = nRetryWidth;
    cReturn.m_nLeft = nLeft + nRetryWidth + MGDEATH_BUTTON_SPACE;
    cReturn.m_nWidth = nReturnWidth;
    m_btnRetry.SetExtent(cRetry);
    m_btnReturn.SetExtent(cReturn);

    m_btnRetry.AddEvent(GUIEVENT_ACTIVATE, this, (PFNGUIEVENT)&CPanelMGDeath::OnRetry);
    m_btnRetry.AddEvent(GUIEVENT_SELECT, this, (PFNGUIEVENT)&CPanelMGDeath::OnRetry);
    m_btnReturn.AddEvent(GUIEVENT_ACTIVATE, this, (PFNGUIEVENT)&CPanelMGDeath::OnReturn);
    m_btnReturn.AddEvent(GUIEVENT_SELECT, this, (PFNGUIEVENT)&CPanelMGDeath::OnReturn);
    SetActiveControl(&m_btnRetry, FALSE);
    AddEvent(GUIEVENT_BACK, this, (PFNGUIEVENT)&CPanelMGDeath::OnReturn);
    StopLoadFromLayout();
}

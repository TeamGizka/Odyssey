///////////////////////////////////////////////////////////////////////////////
//  cmgmultiplayer.cpp
//
//  The page that starts the mini-game without a campaign.
///////////////////////////////////////////////////////////////////////////////

#include "exobase.h"
#include "cmgmultiplayer.h"
#include "cguimanager.h"
#include "cpanelmgspecialselect.h"
#include "cappbase.h"
#include "ccampaign.h"
#include "cgameoptions.h"

CPanelMGMultiplayer::CPanelMGMultiplayer(CManagerWarriors* pManager, int nNumPlayers)
    : CGuiPanel(pManager)
{
    StartLoadFromLayout("mg_multiplayer");
    AddEvent(GUIEVENT_ACTIVATE, this, (PFNGUIEVENT)&CPanelMGMultiplayer::OnStartButton);
    AddEvent(GUIEVENT_MOUSE_CLICK, this, (PFNGUIEVENT)&CPanelMGMultiplayer::OnStartButton);
    InitControl(m_lblTitle, "TGuiLabel", TRUE);
    SetActiveControl(&m_lblTitle, FALSE);
    StopLoadFromLayout();
    m_nNumPlayers = nNumPlayers;
}

void CPanelMGMultiplayer::OnStartButton(CGuiControl* pControl, long nParam)
{
    if (nParam > 0)
    {
        g_pAppBase->GetGameOptions()->SaveToDisk();
        SetVisible(FALSE);
        g_pAppBase->GetCampaign()->New();
        g_pAppBase->GetGuiManager()->m_bGameSceneSaved = TRUE;
        g_pAppBase->GetGuiManager()->NewPanel(PANEL_MG_SPECIAL_SELECT, 0);
        CPanelMGSpecialSelect* pSelect = (CPanelMGSpecialSelect*)g_pAppBase->GetGuiManager()->GetPanel(PANEL_MG_SPECIAL_SELECT);
        CExoString sNone;
        pSelect->SetMGData(0, sNone, sNone, false, -1, true);
        CManagerWarriors* pManager = g_pAppBase->GetGuiManager();
        if (pManager->m_pMGMultiplayer != NULL)
        {
            pManager->m_pMGMultiplayer->SetToBeDeleted(FALSE);
            pManager->m_pMGMultiplayer = NULL;
        }
    }
}

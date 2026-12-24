#include "exobase.h"
#include "appmanager.h"
#include "clientexoapp.h"
#include "serverexoapp.h"
#include "partytables.h"
#include "nwcarea.h"
#include "nwsarea.h"
#include "nwcmodule.h"
#include "nwccreature.h"
#include "nwsobject.h"
#include "guiingame.h"
#include "swguiingame.h"
#include "swguiingame.inl"
#include "swguiingamesolomodequery.h"
// PC 0x006C2270  Xbox 0x000F4E80
CSWGuiInGameSoloModeQuery::CSWGuiInGameSoloModeQuery(CSWGuiManager* pManager)
    : CSWGuiMessageBox(pManager)
{
    m_nQuery = 0;
}
// PC 0x006C2310  Xbox 0x000F4C60
void CSWGuiInGameSoloModeQuery::Draw(float fElapsed)
{
    CSWCCreature* pPlayerCreature =
        g_pAppManager->m_pClientExoApp->GetPlayerCreature();
    CSWSCreature* pServerCreature = NULL;
    if (pPlayerCreature != NULL)
    {
        pServerCreature = pPlayerCreature->GetServerCreature();
    }

    CSWSArea* pServerArea = NULL;
    if (g_pAppManager->m_pClientExoApp->GetModule() != NULL)
    {
        CSWCModule* pModule = g_pAppManager->m_pClientExoApp->GetModule();
        if (pModule->m_pArea != NULL)
        {
            pServerArea = pModule->m_pArea->GetServerArea();
        }
    }

    if (g_pAppManager->m_pClientExoApp->GetInGameGui()->m_nGlobalDialogState != 0 ||
        (pServerArea != NULL && pServerArea->m_bTransitionPending) ||
        g_pAppManager->m_pClientExoApp->GetAreaNotReadyToDisplay() != 0 ||
        (pServerCreature != NULL &&
         (pServerCreature->GetDead() || pServerCreature->GetDeadTemp())))
    {
        SetModal(FALSE);
    }

    return CSWGuiPanel::Draw(fElapsed);
}
// PC 0x006C2400  Xbox 0x000F4D40
void CSWGuiInGameSoloModeQuery::HandleInputEvent(int nEvent, int nState)
{
    if (nState != 0)
    {
        switch (nEvent)
        {
        case GUIEVENT_A_BUTTON:
        case GUIEVENT_START_BUTTON:
#ifndef _XBOX
        case SWGUI_MESSAGEEVENT_OK:
#endif
        {
            CSWCCreature* pPlayerCreature =
                g_pAppManager->m_pClientExoApp->GetPlayerCreature();
            g_pAppManager->m_pClientExoApp->TogglePartyFollow();
            if (pPlayerCreature != NULL && m_nQuery != 0)
            {
                pPlayerCreature->PerformSkill(2, 0, pPlayerCreature->m_nId);
            }
        }
        case GUIEVENT_B_BUTTON:
        case GUIEVENT_BACK_BUTTON:
#ifndef _XBOX
        case SWGUI_MESSAGEEVENT_CANCEL:
#endif
            (g_pAppManager->m_pClientExoApp->GetInGameGui())
                ->HideSoloMode();
            return;
        }
    }
    return CSWGuiMessageBox::HandleInputEvent(nEvent, nState);
}
// PC 0x006C24A0  Xbox 0x000F4DE0
void CSWGuiInGameSoloModeQuery::SetQueryText(int nQuery)
{
    if (nQuery != 0)
    {
        SetMessage(37890);
    }
    else if (g_pAppManager->m_pServerExoApp->GetPartyTable()->m_bSoloMode)
    {
        if (g_pAppManager->m_pClientExoApp->GetPlayerCreature()->m_bRunning)
        {
            SetMessage(37892);
        }
        else
        {
            SetMessage(37891);
        }
    }
    else
    {
        SetMessage(37889);
    }
    m_nQuery = nQuery;
}

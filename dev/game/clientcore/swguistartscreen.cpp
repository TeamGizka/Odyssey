#include "swguistartscreen.h"

#include "appmanager.h"
#include "clientexoapp.h"
#include "guiingame.h"
#include "swmain.h"

#define STARTSCREEN_ATTRACT_TIME 90.0f
// Xbox 0x000B6570
void CSWGuiStartScreen::HandleInputEvent(int nEvent, int nState)
{
    if (nState)
    {
        if (nEvent == GUIEVENT_A_BUTTON || nEvent == GUIEVENT_START_BUTTON)
        {
            m_pManager->PlayGuiSound(CSWGuiManager::GUISOUND_CLICKED_DEFAULT);
            g_pAppManager->m_pClientExoApp->DisplayMainMenu(TRUE);
        }
    }
}
// Xbox 0x000B65B0
void CSWGuiStartScreen::Draw(float fElapsed)
{
    if (!g_pAppManager->m_pClientExoApp->IsMoviePlaying())
    {
        m_fIdleTime += fElapsed;
        if (m_bResetIdleTime)
        {
            m_fIdleTime = 0.0f;
            m_bResetIdleTime = 0;
        }

        CSWGuiPanel::Draw(fElapsed);

        if (m_fIdleTime > STARTSCREEN_ATTRACT_TIME)
        {
            BOOL bSkipped = FALSE;
            m_fIdleTime = 0.0f;
            g_pAppManager->GetClientExoApp()->PlayMovie("sizzle", bSkipped, TRUE, FALSE);
            m_bResetIdleTime = 1;
            if (bSkipped)
            {
                g_pAppManager->GetClientExoApp()->DisplayMainMenu(TRUE);
            }
        }
    }
}
// Xbox 0x000B66C0
CSWGuiStartScreen::CSWGuiStartScreen(CSWGuiManager* pManager)
    : CSWGuiPanel(pManager)
{
    if (m_pManager == NULL)
    {
        m_pManager = g_pAppManager->m_pClientExoApp->GetSWGuiManager();
    }

    StartLoadFromLayout("startscreen");
    InitControl(m_lblStartText, "LBL_STARTTEXT", TRUE);
    StopLoadFromLayout();

    CSWGuiTextParams* pParams = &m_lblStartText.m_cText.m_cParams;
    pParams->m_bPulsing = 1;
    m_fIdleTime = 0.0f;
    m_bResetIdleTime = 1;
    g_pAppManager->m_pClientExoApp->GetInGameGui()->SetGlobalUnpauseableState(FALSE);
}

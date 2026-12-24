#include "swguistartscreen.h"

#include "appmanager.h"
#include "clientexoapp.h"
#include "guiingame.h"
#include "swmain.h"

#define STARTSCREEN_ATTRACT_TIME 90.0f

void CSWGuiStartScreen::HandleInputEvent(int nEvent, int nState)  // Xbox 0x000B4A90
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

void CSWGuiStartScreen::Draw(float fElapsed)  // Xbox 0x000B4AD0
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
#ifdef _XBOX
            g_pExoInput->StartAttemptedBind();
#endif
            g_pAppManager->GetClientExoApp()->PlayMovie("Trailer", bSkipped, TRUE, FALSE, 0);
            m_bResetIdleTime = 1;
        }
    }
}

CSWGuiStartScreen::CSWGuiStartScreen(CSWGuiManager* pManager)  // Xbox 0x000B4BA0
    : CSWGuiPanel(pManager)
{
    if (m_pManager == NULL)
    {
        m_pManager = g_pAppManager->m_pClientExoApp->GetSWGuiManager();
    }

#ifdef _XBOX
    StartLoadFromLayout("startscreen_x");
#else
    StartLoadFromLayout("startscreen");
#endif
    InitControl(m_lblStartText, "LBL_STARTTEXT", TRUE);
#ifdef _XBOX
    InitControl(m_lblGameLogo, "LBL_GAMELOGO", 1);
    InitControl(m_lblLegalText, "LEGALTXT", 1);
#endif
    StopLoadFromLayout();

    CSWGuiTextParams* pParams = &m_lblStartText.m_cText.m_cParams;
    pParams->m_bPulsing = 1;
    m_fIdleTime = 0.0f;
    m_bResetIdleTime = 1;
    g_pAppManager->m_pClientExoApp->GetInGameGui()->SetGlobalUnpauseableState(FALSE);
}

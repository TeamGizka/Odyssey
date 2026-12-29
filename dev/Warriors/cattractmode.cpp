///////////////////////////////////////////////////////////////////////////////
//  cattractmode.cpp
//
//  The movie the game plays when nobody touches the main menu.
///////////////////////////////////////////////////////////////////////////////

#include "exobase.h"
#include "../Math3D/math3d.h"
#include "cattractmode.h"
#include "cappbase.h"
#include "cguimanager.h"
#include "cpanelloadingscreen.h"

#define ATTRACTMODE_MOVIE       "attract"

// PC 0x00412120
CAttractMode::CAttractMode()
{
    m_sLoadMovie = ATTRACTMODE_MOVIE;
}

CAttractMode::~CAttractMode()
{
}

// PC 0x004121C0
BOOL CAttractMode::BeginAttractMode()
{
    g_pAppBase->m_cXbInput.SetActiveGamepad(-1, 0);
    g_pAppBase->GetGuiManager()->NewPanel(PANEL_LOADING_SCREEN, 0);
    ((CPanelLoadingScreen*)g_pAppBase->GetGuiManager()->GetPanel(PANEL_LOADING_SCREEN))->SetMovieName(GetLoadMovie());
    ((CPanelLoadingScreen*)g_pAppBase->GetGuiManager()->GetPanel(PANEL_LOADING_SCREEN))->m_bThreadedMovie = FALSE;
    g_pAppBase->m_bPlayingMovie = TRUE;
    UpdateScreen(FALSE, TRUE);
    g_pAppBase->GetGuiManager()->DeletePanel(PANEL_LOADING_SCREEN);
    g_pAppBase->m_bPlayingMovie = FALSE;
    CGuiManager::m_MouseInfo.ShowMouseCursor();
    g_pAppBase->DeactivateAttractMode();
    return TRUE;
}

// PC 0x00412170
CExoString CAttractMode::GetLoadMovie()
{
    if (m_sLoadMovie != NULL)
    {
        return m_sLoadMovie;
    }
    return "";
}

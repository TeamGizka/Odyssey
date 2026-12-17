///////////////////////////////////////////////////////////////////////////////
//  cfloatypanels.cpp
//
//  The panels that float over the game.
///////////////////////////////////////////////////////////////////////////////

#include <windows.h>
#include "exobase.h"
#include "cguimanager.h"
#include "cfloatypanels.h"

// PC 0x0051A260
CPanelFloaty::CPanelFloaty(CManagerWarriors* pManager)
    : CGuiPanel(pManager)
{
    m_bGrabsInput = TRUE;
    m_bDrawOverInGameLoop = FALSE;
}

// PC 0x0051A290
void CPanelFloaty::Draw(float fElapsed)
{
    if (m_bDrawOverInGameLoop || m_pManager->AsWarriorsManager()->GetPanel(PANEL_IN_GAME_LOOP) == NULL)
    {
        CGuiPanel::Draw(fElapsed);
    }
}

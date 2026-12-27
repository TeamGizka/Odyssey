///////////////////////////////////////////////////////////////////////////////
//  cpanele3focusmode.cpp
//
//  The names of the buttons while the game is in focus mode or free target mode.
///////////////////////////////////////////////////////////////////////////////

#include "exobase.h"
#include "cguimanager.h"
#include "cpanele3focusmode.h"
#include "cappbase.h"

// PC 0x0054F720
CPanelE3FocusMode::CPanelE3FocusMode(CManagerWarriors* pManager)
    : CGuiPanel(pManager)
{
    StartLoadFromLayout("e3focusmode");
    InitControl(m_lblText, "LabelText", TRUE);
    InitControl(m_lblYText, "lYText", TRUE);
    InitControl(m_lblTextShadow, "labeltexts", TRUE);
    InitControl(m_lblYTextShadow, "lytexts", TRUE);
    StopLoadFromLayout();
}

// PC 0x0054FA30
void CPanelE3FocusMode::Draw(float fElapsed)
{
    if (!g_pAppBase->GetGamePaused() && !g_pAppBase->m_bCombatPaused)
    {
        CGuiPanel::Draw(fElapsed);
    }
}

// PC 0x0054F8B0
CPanelFreeTargetMode::CPanelFreeTargetMode(CManagerWarriors* pManager)
    : CGuiPanel(pManager)
{
    StartLoadFromLayout("FreeTargetMode");
    InitControl(m_lblText, "LabelText", TRUE);
    InitControl(m_lblExit, "lExit", TRUE);
    InitControl(m_lblTextShadow, "labeltexts", TRUE);
    InitControl(m_lblExitShadow, "lexits", TRUE);
    StopLoadFromLayout();
}

// PC 0x0054FA30
void CPanelFreeTargetMode::Draw(float fElapsed)
{
    if (!g_pAppBase->GetGamePaused() && !g_pAppBase->m_bCombatPaused)
    {
        CGuiPanel::Draw(fElapsed);
    }
}

///////////////////////////////////////////////////////////////////////////////
//  cpanele3quitgame.cpp
//
//  The question before the demo is left.
///////////////////////////////////////////////////////////////////////////////

#include "exobase.h"
#include "cguimanager.h"
#include "cpanele3quitgame.h"

// PC 0x0054FBA0
void CPanelE3QuitGame::OnPress(CGuiControl* pControl, long nParam)
{
    m_pManager->AsWarriorsManager()->DeletePanel(PANEL_E3_QUIT_GAME);
}

// PC 0x0054FBC0
CPanelE3QuitGame::CPanelE3QuitGame(CManagerWarriors* pManager)
    : CGuiPanel(pManager)
{
    StartLoadFromLayout("e3quitgame");
    InitControl(m_lblAsk, "LabelAsk", TRUE);
    InitControl(m_lblYes, "LabelYes", TRUE);
    InitControl(m_lblYesIcon, "LabelYesIcon", TRUE);
    InitControl(m_lblNo, "LabelNo", TRUE);
    InitControl(m_lblNoIcon, "LabelNoIcon", TRUE);
    AddEvent(GUIEVENT_ACTIVATE, this, (PFNGUIEVENT)&CPanelE3QuitGame::OnPress);
    AddEvent(GUIEVENT_BACK, this, (PFNGUIEVENT)&CPanelE3QuitGame::OnPress);
    StopLoadFromLayout();
}

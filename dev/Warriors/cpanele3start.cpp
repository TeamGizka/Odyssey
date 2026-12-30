///////////////////////////////////////////////////////////////////////////////
//  cpanele3start.cpp
//
//  The start screen of the E3 demonstration.
///////////////////////////////////////////////////////////////////////////////

#include "cpanele3start.h"

#include "cappbase.h"
#include "exomovieplayer.h"
#include "cguimanager.h"
#include "cpanelcharselect.h"
#include "cpanelload.h"
#include "cpanelmenu.h"
#include "crebootinfo.h"

extern int E3;

// PC 0x00550250
CPanelE3Start::CPanelE3Start(CManagerWarriors* pManager)
    : CGuiPanel(pManager)
{
    StartLoadFromLayout("e3demostart");
    InitControl(m_btnDemo1, "ButtonDemo1", TRUE);
    InitControl(m_btnDemo2, "ButtonDemo2", TRUE);
    InitControl(m_btnDemo3, "ButtonDemo3", TRUE);
    InitControl(m_lblScreen[0], "LabelScreen1", TRUE);
    InitControl(m_lblScreen[1], "LabelScreen2", TRUE);
    InitControl(m_lblScreen[2], "LabelScreen3", TRUE);
    InitControl(m_lblLogo, "LabelLogo", TRUE);
    InitControl(m_lblDescription, "LabelDescription", TRUE);
    InitControl(m_lblHelp, "LabelHelp", TRUE);
    InitControl(m_lblA, "LabelA", TRUE);
    StopLoadFromLayout();
    AddEvent(GUIEVENT_BACK, this, (PFNGUIEVENT)&CPanelE3Start::OnBackButton);
    AddEvent(GUIEVENT_X, this, (PFNGUIEVENT)&CPanelE3Start::OnStartAttractModeButton);
    AddEvent(GUIEVENT_Y, this, (PFNGUIEVENT)&CPanelE3Start::OnLoadButton);
    m_btnDemo1.AddEvent(GUIEVENT_ACTIVATE, this, (PFNGUIEVENT)&CPanelE3Start::OnSelectButton);
    m_btnDemo2.AddEvent(GUIEVENT_ACTIVATE, this, (PFNGUIEVENT)&CPanelE3Start::OnSelectButton);
    m_btnDemo3.AddEvent(GUIEVENT_ACTIVATE, this, (PFNGUIEVENT)&CPanelE3Start::OnSelectButton);

    m_pMoviePlayer1 = new CExoMoviePlayer;
    m_pMoviePlayer2 = new CExoMoviePlayer;
    m_pMoviePlayer3 = new CExoMoviePlayer;
    m_sMovie[0] = "e3start";
    m_sMovie[1] = "e3Demo2";
    m_sMovie[2] = "e3Demo3";
    m_cScreenExtent[0] = m_lblScreen[0].m_cExtent;
    m_cScreenExtent[1] = m_lblScreen[1].m_cExtent;
    m_cScreenExtent[2] = m_lblScreen[2].m_cExtent;
    m_lblScreen[0].SetEnabledFlag(FALSE);
    m_lblScreen[1].SetEnabledFlag(FALSE);
    m_lblScreen[2].SetEnabledFlag(FALSE);
    SetActiveControl(&m_btnDemo1, FALSE);
}

// PC 0x0054FFC0
CPanelE3Start::~CPanelE3Start()
{
    delete m_pMoviePlayer1;
    m_pMoviePlayer1 = NULL;
    delete m_pMoviePlayer2;
    m_pMoviePlayer2 = NULL;
    delete m_pMoviePlayer3;
    m_pMoviePlayer3 = NULL;
}

// PC 0x0054FE60
void CPanelE3Start::OnBackButton(CGuiControl* pControl, long nParam)
{
    if (nParam == 1)
    {
        m_pManager->AsWarriorsManager()->DeletePanel(PANEL_E3_START);
        m_pManager->AsWarriorsManager()->GetMenu()->ShowTitleControls(TRUE);
        g_pAppBase->m_bInMainMenu = TRUE;
        m_pManager->PlayGuiSound(GUI_SOUND_B_BUTTON);
    }
}

// PC 0x0054FEB0
void CPanelE3Start::OnStartAttractModeButton(CGuiControl* pControl, long nParam)
{
    if (nParam > 0)
    {
        g_pAppBase->ActivateAttractMode();
    }
}

// PC 0x00550130
void CPanelE3Start::OnSelectButton(CGuiControl* pControl, long nParam)
{
    if (pControl != NULL && nParam == 1)
    {
        CRebootInfoQuickStart* pRebootInfo = new CRebootInfoQuickStart;
        if (pControl == &m_btnDemo1)
        {
            pRebootInfo->SetDirectory("d:\\demo1");
        }
        else if (pControl == &m_btnDemo2)
        {
            pRebootInfo->SetDirectory("d:\\demo2");
        }
        else if (pControl == &m_btnDemo3)
        {
            pRebootInfo->SetDirectory("d:\\demo3");
        }
        m_pManager->AsWarriorsManager()->NewPanel(PANEL_CHARACTER_SELECT, 0);
        m_pManager->AsWarriorsManager()->GetCharacterSelect()->m_pRebootInfo = pRebootInfo;
        m_pManager->AsWarriorsManager()->DeletePanel(PANEL_E3_START);
        m_pManager->AsWarriorsManager()->DeletePanel(PANEL_MENU);
    }
}

// PC 0x0054FED0
void CPanelE3Start::UpdateMovies(float fElapsed)
{
    if (!m_pMoviePlayer1->IsMoviePlaying())
    {
        m_pMoviePlayer1->StartMovie(m_sMovie[0]);
        m_pMoviePlayer1->RemoveInputClass();
    }
    else
    {
        CGuiExtent cExtent = m_lblScreen[0].m_cExtent;
        m_pMoviePlayer1->SetFrameTime(fElapsed);
        m_pMoviePlayer1->RenderFrame(TRUE, cExtent.m_nLeft, cExtent.m_nTop, cExtent.m_nWidth, cExtent.m_nHeight);
    }
}

// PC 0x0054FF40
void CPanelE3Start::Draw(float fElapsed)
{
    UpdateMovies(fElapsed);
    CGuiPanel::Draw(fElapsed);
}

// PC 0x0054FF60
void CPanelE3Start::OnLoadButton(CGuiControl* pControl, long nParam)
{
    if (E3 == BUILDTYPE_KIOSK || E3 == BUILDTYPE_COVERMOUNT)
    {
        m_pManager->AsWarriorsManager()->NewPanel(PANEL_LOAD, 0);
        m_pManager->AsWarriorsManager()->GetLoad()->SetInGame(FALSE);
        m_pManager->AsWarriorsManager()->DeletePanel(PANEL_E3_START);
        m_pManager->AsWarriorsManager()->DeletePanel(PANEL_MENU);
    }
}

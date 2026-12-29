///////////////////////////////////////////////////////////////////////////////
//  cpanelesrb.cpp
//
//  The rating, the logos and the legal text before the title screen.
///////////////////////////////////////////////////////////////////////////////

#include "cpanelesrb.h"

#include "cappbase.h"
#include "cguimanager.h"
#include "cpanelloadingscreen.h"
#include "crebootinfo.h"
#include "../exosound/exosound.h"
#include "../CommonInclude/Lti/SettingsSerializer.h"

extern int Kiosk;

#define STRREF_SEIZURE_WARNING      117344
#define STRREF_LEGAL                22274

#define ESRB_NEXT_PANEL_TIME        0.01f

// PC 0x00551240
CPanelESRB::CPanelESRB(CManagerWarriors* pManager)
    : CGuiPanel(pManager), m_nPanel(ESRB_PANEL_NONE), m_fPanelTime(0.0f), m_bCanSkip(FALSE)
{
    StartLoadFromLayout("esrb");
    AddEvent(GUIEVENT_ACTIVATE, this, (PFNGUIEVENT)&CPanelESRB::OnA);
    AddEvent(GUIEVENT_BACK, this, (PFNGUIEVENT)&CPanelESRB::OnA);
    AddEvent(GUIEVENT_X, this, (PFNGUIEVENT)&CPanelESRB::OnA);
    AddEvent(GUIEVENT_MOUSE_CLICK, this, (PFNGUIEVENT)&CPanelESRB::OnA);
    AddEvent(GUIEVENT_MOUSE_DOWN, this, (PFNGUIEVENT)&CPanelESRB::OnA);
    InitControl(m_lblLegal, "lLegal", TRUE);
    StopLoadFromLayout();

    m_pScrollingLabel = new CGuiLabelScrolling;
    m_pScrollingLabel->Initialize(m_lblLegal.m_cExtent, &m_lblLegal);
    CGuiExtent cViewPort = m_pScrollingLabel->m_cExtent;
    m_pScrollingLabel->SetViewPort(cViewPort);
    AddControl(m_pScrollingLabel);
    SetActiveControl(m_pScrollingLabel, FALSE);

    g_pAppBase->m_bInMainMenu = FALSE;
    if (SettingsSerializer::GetSetting("Render", "NoLogos", 0, false, true) != 0 ||
        SettingsSerializer::GetSetting("Render", "NoMovies", 0, false, true) != 0)
    {
        m_nPanel = ESRB_PANEL_NO_LOGOS;
    }
    CGuiManager::m_MouseInfo.HideMouseCursor();
    NextPanel();
}

// PC 0x005507C0
CPanelESRB::~CPanelESRB()
{
    CGuiManager::m_MouseInfo.ShowMouseCursor();
    if (m_pScrollingLabel != NULL)
    {
        delete m_pScrollingLabel;
        m_pScrollingLabel = NULL;
    }
}

// PC 0x0055D6B0
void CPanelESRB::Draw(float fElapsed)
{
    CGuiPanel::Draw(fElapsed);
}

// PC 0x005511D0
void CPanelESRB::Update(float fElapsed)
{
    CGuiPanel::Update(fElapsed);
    if (m_fPanelTime > 0.0f)
    {
        m_fPanelTime -= fElapsed;
        if (m_fPanelTime <= 0.0f)
        {
            NextPanel();
        }
    }
}

// PC 0x00550840
void CPanelESRB::OnScrollDone(CGuiControl* pControl, long nParam)
{
    switch (m_nPanel)
    {
    case ESRB_PANEL_SEIZURE:
        m_fPanelTime = 3.0f;
        break;
    case ESRB_PANEL_LEGAL:
        m_fPanelTime = 5.0f;
        break;
    }
}

// PC 0x00551220
void CPanelESRB::OnA(CGuiControl* pControl, long nParam)
{
    if (nParam > 0 && m_bCanSkip)
    {
        NextPanel();
    }
}

#pragma inline_recursion(on)
// PC 0x00550F30
void CPanelESRB::NextPanel()
{
    m_nPanel++;
    switch (m_nPanel)
    {
    case ESRB_PANEL_NONE:
        NextPanel();
        break;
    case ESRB_PANEL_SEIZURE:
        ShowSeizure();
        break;
    case ESRB_PANEL_ESRB:
        ShowESRB();
        break;
    case ESRB_PANEL_LTI_BLANK:
        ShowLTI_BLANK();
        break;
    case ESRB_PANEL_LTIGM:
        ShowLTIGM();
        break;
    case ESRB_PANEL_2KG:
        Show2KG();
        break;
    case ESRB_PANEL_LTIGM_2:
        ShowLTIGM();
        break;
    case ESRB_PANEL_BIOWARE:
        ShowBioware();
        break;
    case ESRB_PANEL_NO_LOGOS:
        m_fPanelTime = ESRB_NEXT_PANEL_TIME;
        break;
    case ESRB_PANEL_LEGAL:
        ShowLegal();
        g_pAppBase->RequestCacheList("backgroundmenu", NULL);
        break;
    }
    if (m_nPanel == ESRB_PANEL_DONE)
    {
        g_pAppBase->ResetIdleTime();
        g_pAppBase->m_bInMainMenu = TRUE;
        m_pManager->AsWarriorsManager()->DeletePanel(PANEL_ESRB);
    }
}

// PC 0x005508E0
void CPanelESRB::ShowSeizure()
{
    if (!Kiosk)
    {
        NextPanel();
        return;
    }
    m_pBackground->SetFillImage("black");
    m_pScrollingLabel->SetEnabledFlag(TRUE);
    m_lblLegal.SetEnabledFlag(FALSE);
    m_pScrollingLabel->SetStrRef(STRREF_SEIZURE_WARNING);
    SetScrollingParameters();
}

// PC 0x00551170
void CPanelESRB::ShowESRB()
{
    if (!Kiosk)
    {
        NextPanel();
        return;
    }
    m_pBackground->SetFillImage("ui_ratings");
    m_pScrollingLabel->m_bEnabled = FALSE;
    m_lblLegal.m_bEnabled = FALSE;
    m_fPanelTime = 4.0f;
}

// PC 0x00550950
void CPanelESRB::ShowLegal()
{
    m_pBackground->SetFillImage("black");
    m_pScrollingLabel->m_bEnabled = FALSE;
    m_lblLegal.m_bEnabled = TRUE;
    m_lblLegal.m_cText.m_cParams.SetStrRef(STRREF_LEGAL);
    m_fPanelTime = 5.0f;
    m_bCanSkip = TRUE;
    if (g_pAppBase->m_pRebootInfo != NULL && g_pAppBase->m_pRebootInfo->GetType() == REBOOT_TYPE_MINIGAME)
    {
        g_pAppBase->RequestCacheList("minigame", NULL);
        g_pExoSound->InitMusic(TRUE);
    }
    else
    {
        g_pExoSound->InitMusic(FALSE);
    }
}

void CPanelESRB::ShowScrollingLabel(BOOL bShow)
{
    m_pScrollingLabel->SetEnabledFlag(bShow);
}

// PC 0x00550870
void CPanelESRB::SetScrollingParameters()
{
    m_pScrollingLabel->AddEventDONESCROLL(this, (PFNGUIEVENT)&CPanelESRB::OnScrollDone);
    m_pScrollingLabel->m_fScrollSpeed = 0.7f;
    m_pScrollingLabel->m_fScrollDelay = 1.0f;
    m_pScrollingLabel->m_nScrollDirection = -1;
}

// PC 0x00550A30
void CPanelESRB::ShowLTI_BLANK()
{
    m_pBackground->SetFillImage("black");
    m_pScrollingLabel->m_bEnabled = FALSE;
    m_lblLegal.m_bEnabled = FALSE;
    g_pAppBase->GetGuiManager()->NewPanel(PANEL_LOADING_SCREEN, 0);
    g_pAppBase->GetGuiManager()->GetLoadingScreen()->SetMovieName("GrayMatr");
    g_pAppBase->GetGuiManager()->GetLoadingScreen()->m_bThreadedMovie = FALSE;
    g_pAppBase->m_bPlayingMovie = TRUE;
    UpdateScreen(FALSE, TRUE);
    g_pAppBase->GetGuiManager()->DeletePanel(PANEL_LOADING_SCREEN);
    g_pAppBase->m_bPlayingMovie = FALSE;
    m_fPanelTime = ESRB_NEXT_PANEL_TIME;
}

// PC 0x00550B70
void CPanelESRB::Show2KG()
{
    m_pBackground->SetFillImage("black");
    m_pScrollingLabel->m_bEnabled = FALSE;
    m_lblLegal.m_bEnabled = FALSE;
    g_pAppBase->GetGuiManager()->NewPanel(PANEL_LOADING_SCREEN, 0);
    g_pAppBase->GetGuiManager()->GetLoadingScreen()->SetMovieName("publisher");
    g_pAppBase->GetGuiManager()->GetLoadingScreen()->m_bThreadedMovie = FALSE;
    g_pAppBase->m_bPlayingMovie = TRUE;
    UpdateScreen(FALSE, TRUE);
    g_pAppBase->GetGuiManager()->DeletePanel(PANEL_LOADING_SCREEN);
    g_pAppBase->m_bPlayingMovie = FALSE;
    m_fPanelTime = ESRB_NEXT_PANEL_TIME;
}

// PC 0x00550CB0
void CPanelESRB::ShowLTIGM()
{
    m_pBackground->SetFillImage("black");
    m_pScrollingLabel->m_bEnabled = FALSE;
    m_lblLegal.m_bEnabled = FALSE;
    g_pAppBase->GetGuiManager()->NewPanel(PANEL_LOADING_SCREEN, 0);
    g_pAppBase->GetGuiManager()->GetLoadingScreen()->SetMovieName("black");
    g_pAppBase->GetGuiManager()->GetLoadingScreen()->m_bThreadedMovie = FALSE;
    g_pAppBase->m_bPlayingMovie = TRUE;
    UpdateScreen(FALSE, TRUE);
    g_pAppBase->GetGuiManager()->DeletePanel(PANEL_LOADING_SCREEN);
    g_pAppBase->m_bPlayingMovie = FALSE;
    m_fPanelTime = ESRB_NEXT_PANEL_TIME;
}

// PC 0x00550DF0
void CPanelESRB::ShowBioware()
{
    m_pBackground->SetFillImage("black");
    m_pScrollingLabel->m_bEnabled = FALSE;
    m_lblLegal.m_bEnabled = FALSE;
    g_pAppBase->GetGuiManager()->NewPanel(PANEL_LOADING_SCREEN, 0);
    g_pAppBase->GetGuiManager()->GetLoadingScreen()->SetMovieName("BWlogo");
    g_pAppBase->GetGuiManager()->GetLoadingScreen()->m_bThreadedMovie = FALSE;
    g_pAppBase->m_bPlayingMovie = TRUE;
    UpdateScreen(FALSE, TRUE);
    g_pAppBase->GetGuiManager()->DeletePanel(PANEL_LOADING_SCREEN);
    g_pAppBase->m_bPlayingMovie = FALSE;
    m_fPanelTime = ESRB_NEXT_PANEL_TIME;
}

void CPanelESRB::ShowMGS()
{
    m_fPanelTime = ESRB_NEXT_PANEL_TIME;
}

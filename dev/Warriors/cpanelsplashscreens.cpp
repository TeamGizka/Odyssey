///////////////////////////////////////////////////////////////////////////////
//  cpanelsplashscreens.cpp
//
//  The images of a table shown one after the other, each for its time.
///////////////////////////////////////////////////////////////////////////////

#include "exobase.h"
#include "exo2da.h"
#include "cpanelsplashscreens.h"
#include "cappbase.h"
#include "crebootinfo.h"
#include "../exosound/exosound.h"

extern unsigned __int64 g_nCurrentUpdate;

// The columns of the table
#define SPLASH_COLUMN_IMAGE         0
#define SPLASH_COLUMN_SECONDS       1
#define SPLASH_COLUMN_SKIPPABLE     2

// The music ends this many seconds before the last image does.
#define SPLASH_MUSIC_FADE_SECONDS   4

// PC 0x00582E30
CPanelSplashScreens::CPanelSplashScreens(CManagerWarriors* pManager, const CResRef& c2DA)
    : CGuiPanel(pManager)
{
    g_pExoSound->Pause(FALSE);
    m_bMusicStopped = FALSE;
    AddEvent(GUIEVENT_ACTIVATE, this, (PFNGUIEVENT)&CPanelSplashScreens::OnSkip);
    AddEvent(GUIEVENT_MOUSE_CLICK, this, (PFNGUIEVENT)&CPanelSplashScreens::OnSkip);
    StartLoadFromLayout("splash");
    StopLoadFromLayout();
    m_p2DA = new C2DA(c2DA, FALSE);
    m_p2DA->Load2DArray();
    m_nCurrent = 0;
    DisplayCurrent();
}

// PC 0x00582AC0
CPanelSplashScreens::~CPanelSplashScreens()
{
    if (m_p2DA)
    {
        delete m_p2DA;
    }
    g_pExoSound->Pause(FALSE);
    g_pExoSound->SetMusicState(g_pExoSound->m_nMusicState, FALSE, FALSE);
}

// PC 0x00582E10
void CPanelSplashScreens::OnSkip(CGuiControl* pControl, long nParam)
{
    if (nParam > 0 && m_bSkippable)
    {
        m_nCurrent++;
        DisplayCurrent();
    }
}

// PC 0x00582B40
void CPanelSplashScreens::DisplayCurrent()
{
    CResRef cImage;
    CExoString sImage;
    int nSeconds;
    if (m_nCurrent >= m_p2DA->GetNumRows())
    {
        int nRow = m_nCurrent - 1;
        m_p2DA->GetCExoStringEntry(nRow, SPLASH_COLUMN_IMAGE, &sImage);
        cImage = sImage;
        SetBackground(cImage);
        g_pAppBase->SetRebootInfo(new CRebootInfoEndGame, FALSE);
        return;
    }
    m_p2DA->GetCExoStringEntry(m_nCurrent, SPLASH_COLUMN_IMAGE, &sImage);
    m_p2DA->GetINTEntry(m_nCurrent, SPLASH_COLUMN_SECONDS, &nSeconds);
    m_p2DA->GetINTEntry(m_nCurrent, SPLASH_COLUMN_SKIPPABLE, &m_bSkippable);
    m_nEndUpdate = g_nCurrentUpdate + nSeconds * (int)(1.0f / g_pAppBase->GetFrameTime());
    cImage = sImage;
    SetBackground(cImage);
}

// PC 0x00582D10
void CPanelSplashScreens::Draw(float fElapsed)
{
    CGuiPanel::Draw(fElapsed);
    if (g_nCurrentUpdate > m_nEndUpdate)
    {
        m_nCurrent++;
        DisplayCurrent();
    }
    else if (m_nCurrent == m_p2DA->GetNumRows() - 1)
    {
        if (g_nCurrentUpdate > m_nEndUpdate - SPLASH_MUSIC_FADE_SECONDS * (int)(1.0f / g_pAppBase->GetFrameTime()) && !m_bMusicStopped)
        {
            g_pExoSound->SetMusicState(0, FALSE, TRUE);
            m_bMusicStopped = TRUE;
        }
    }
}

#ifndef _CPANELINGAMELOOP_H_
#define _CPANELINGAMELOOP_H_

#include "cgui.h"
#include "cguicontrol.h"
#include "cguimanager.h"
#include "cgamepause.h"
#include "autorimloader.h"
#include "cpanelplayerstatus.h"

class CManagerWarriors;

///////////////////////////////////////////////////////////////////////////////
//  CGuiButton_OverlayHilite
//
//  A button that draws its border over the hilite while it is active.
///////////////////////////////////////////////////////////////////////////////

class CGuiButton_OverlayHilite : public CGuiButton
{
public:
    virtual void Draw(float fElapsed)
    {
        if (m_bActive)
        {
            m_cBorder.Draw(fElapsed);
        }
        CGuiButton::Draw(fElapsed);
    }
};

// The number of tabs of the in-game ring
#define INGAMELOOP_NUM_TABS         9

///////////////////////////////////////////////////////////////////////////////
//  CPanelInGameLoop
//
//  The ring of the in-game pages: a tab per page (character record, styles,
//  henchmen, amulet, journal, world map, load, save, options) and the page
//  of the current tab (9328 bytes).
///////////////////////////////////////////////////////////////////////////////

class CPanelInGameLoop : public CGuiPanel
{
public:
    CPanelInGameLoop(CManagerWarriors* pManager);
    virtual ~CPanelInGameLoop();

    virtual void HandleInputEvent(int nEvent, long nParam);
    virtual CGuiObject* HitCheckMouse(int nX, int nY);
    virtual void PostCreation()
    {
    }
    virtual void Draw(float fElapsed);
    virtual void Update(float fElapsed);

    void OnBackButton(CGuiControl* pControl, long nParam);
    void CreateCurrentPage();
    void DestroyPage(int nTab);
    CGuiPanel* GetCurrentPage();
    void CheckIfScrollingIsNeeded();
    void MoveAndShowTabName(int nTab);
    void LockCurrentPage(BOOL bLock);
    static void SetCurrentTab(int nTab);
    int GetIndexOfPage(STRREF nStrRef);
    void SetUpJournalPulse();
    void OnMouseMove(CGuiControl* pControl, long nParam);
    void Shutdown();
    void OnLeftTrigger(CGuiControl* pControl, long nParam);
    void OnRightTrigger(CGuiControl* pControl, long nParam);
    void SetActivePage(ePanelTypes nPanel);
    void CreatePanel();
    void FreeFrameBufferTextures();
    int GetCurrentPanelType();
    void ScrollPages(int, int, int);

    void CheckJournalTab()
    {
        CManagerWarriors* pManager = m_pManager->AsWarriorsManager();
        if (pManager->GetPanel(PANEL_PLAYER_STATUS) != NULL)
        {
            pManager = m_pManager->AsWarriorsManager();
            m_btnJournalPulse.m_bEnabled = ((CPanelPlayerStatus*)pManager->GetPanel(PANEL_PLAYER_STATUS))->IsStatusActive(PLAYER_STATUS_JOURNAL_UPDATED);
        }
    }
    void SetExitScript(CExoString sExitScript)
    {
        m_sExitScript = sExitScript;
    }
    void SetWorldMapArea(CExoString sArea)
    {
        m_sWorldMapArea = sArea;
    }

    static int m_iCurrentTab;

    int m_nSelectedTab;                     // +212
    float m_fScrollTime;                    // +216
    float m_fScrollDelay;                   // +220
    BOOL m_bLocked;                          // +224
    CGamePause m_cGamePause;                // +228
    CExoString m_sExitScript;               // +232
    BOOL m_bWaitingForFade;                  // +244
    CAutoFullscreenGuiRimLoader m_cRimLoader;   // +248
    CExoString m_sWorldMapArea;             // +252
    CGuiLabel m_lblUnused264;               // +264
    CGuiLabel m_lblUnused760;               // +760
    CGuiLabel m_lblTabName;                 // +1256
    CGuiLabel m_lblUnused1752;              // +1752
    CGuiButton_OverlayHilite m_btnJournalPulse; // +2248
    CGuiButton m_abtnTabs[INGAMELOOP_NUM_TABS]; // +2956
    int m_nReserved9328;                    // +9328, not named yet
};

#endif

#include "exobase.h"
#include "exoresman.h"
#include "exotlktable.h"
#include "appmanager.h"
#include "clientexoapp.h"
#include "serverexoapp.h"
#include "guiingame.h"
#include "swguiingamepause.h"
#include "swminigame.h"
#include "nwsvartable.h"
#ifndef _XBOX
void CSWGuiInGamePause::Draw(float fElapsed)
{
    return CSWGuiPanel::Draw(fElapsed);
}
#endif
void CSWGuiInGamePause::SetPauseReason(unsigned char nReason)  // PC 0x007206F0 GOG 0x00720400 Xbox 0x001073A0
{
    BOOL bShowPress = TRUE;
    unsigned long nStrRef;

    switch (nReason)
    {
    case CClientExoApp::AUTOPAUSE_ENEMY_SIGHTED:
        nStrRef = STRREF_ENEMY_SIGHTED;
        bShowPress = FALSE;
        break;
    case CClientExoApp::AUTOPAUSE_END_OF_COMBAT_ROUND:
        nStrRef = STRREF_END_OF_COMBAT_ROUND;
        break;
    case CClientExoApp::AUTOPAUSE_ACTION_MENU_USED:
        nStrRef = STRREF_MENU_USED;
        break;
    case CClientExoApp::AUTOPAUSE_NEW_TARGET:
        nStrRef = STRREF_TARGET_CHANGED;
        break;
    case CClientExoApp::AUTOPAUSE_PARTY_MEMBER_KILLED:
        nStrRef = STRREF_PARTY_MEMBER_DOWN;
        break;
    case CGuiInGame::PAUSE_REASON_ACTION_SELECTED:
        nStrRef = STRREF_ACTION_QUEUED;
        break;
    case CClientExoApp::AUTOPAUSE_MINE_SIGHTED:
        nStrRef = STRREF_MINE_SIGHTED;
        bShowPress = FALSE;
        break;
    default:
        nStrRef = STRREF_PAUSED;
        break;
    }

    CExoString sReason =
        g_pAppManager->GetClientExoApp()->GetGUIString(nStrRef);
    m_lblPauseReason.m_cText.m_cParams.SetText(sReason);

    CSWGuiExtent cExtent;
#ifndef _XBOX
    CSWGuiExtent cUnpauseExtent;
#endif

    int nHeight = m_lblPauseReason.m_cText.GetIdealHeight();
    cExtent = m_lblPauseReason.m_cExtent;
    cExtent.m_nHeight = nHeight;
    m_lblPauseReason.SetExtent(cExtent);

    int nTop = nHeight + cExtent.m_nTop + 2;
#ifndef _XBOX
    cUnpauseExtent = cExtent;
#endif

    if (bShowPress)
    {
        m_lblPress.SetVisible(TRUE);
        CExoString sPress =
            g_pAppManager->GetClientExoApp()->GetGUIString(STRREF_PRESS_TO_CONTINUE);
        g_pTlkTable->ParseStr(sPress);
        m_lblPress.m_cText.m_cParams.SetText(sPress);
        nHeight = m_lblPress.m_cText.GetIdealHeight();
        cExtent = m_lblPress.m_cExtent;
        cExtent.m_nHeight = nHeight;
        cExtent.m_nTop = nTop;
        m_lblPress.SetExtent(cExtent);
    }
    else
    {
        m_lblPress.SetVisible(FALSE);
    }

    CSWGuiExtent cPanelExtent = m_cExtent;
    cPanelExtent.m_nHeight = cExtent.m_nTop + cExtent.m_nHeight + 5;
    SetExtent(cPanelExtent);

#ifndef _XBOX
    cUnpauseExtent.m_nHeight = cPanelExtent.m_nHeight;
    m_btnUnpause.SetExtent(cUnpauseExtent);
#endif
}
#ifndef _XBOX
void CSWGuiInGamePause::OnPanelAdded()  // PC 0x00720970 GOG 0x00720680
{
    CSWMiniGame* pMiniGame = g_pAppManager->GetClientExoApp()->GetMiniGame();
    if (pMiniGame != NULL)
    {
        int nAttachType = pMiniGame->m_nAttachType;
        if (nAttachType != CSWMiniGame::ATTACH_PLAYER_MODEL)
        {
            m_cExtent.m_nLeft = (m_pManager->m_nWidth - m_cExtent.m_nWidth) / 2;
            m_cExtent.m_nTop = (m_pManager->m_nHeight - m_cExtent.m_nHeight) / 2;
            m_lblPauseReason.m_cText.m_cParams.SetStrRef(STRREF_PAUSED);
            CExoString sPress =
                g_pAppManager->GetClientExoApp()->GetGUIString(STRREF_PRESS_TO_UNPAUSE_MINIGAME);
            g_pTlkTable->ParseStr(sPress);
            m_lblPress.m_cText.m_cParams.SetText(sPress);
        }
        else
        {
            m_cExtent.m_nLeft = (m_pManager->m_nWidth - m_cExtent.m_nWidth) / 2;
            m_cExtent.m_nTop = (m_pManager->m_nHeight - m_cExtent.m_nHeight) / 2;
            m_lblPauseReason.m_cText.m_cParams.SetStrRef(STRREF_PAUSED);
            CExoString sPress =
                g_pAppManager->GetClientExoApp()->GetGUIString(STRREF_PRESS_TO_FORFEIT);
            g_pTlkTable->ParseStr(sPress);
            m_lblPress.m_cText.m_cParams.SetText(sPress);
        }
    }
    else
    {
        CClientExoApp* pClient = g_pAppManager->GetClientExoApp();
        pClient->GetInGameGui()->SetupPauseGuiExtent(&m_cExtent);
    }
    CSWGuiPanel::OnPanelAdded();
}
#endif
void CSWGuiInGamePause::OnUnpauseButtonPressed(CSWGuiControl* pControl)  // PC 0x00720AE0 GOG 0x007207F0
{
    if (pControl->m_bSelected)
    {
        BOOL bPausedByCombat =
            g_pAppManager->GetClientExoApp()->GetPausedByCombat();
        g_pAppManager->GetClientExoApp()->SetPausedByCombat(bPausedByCombat == FALSE,
                                                          CGuiInGame::PAUSE_REASON_INPUT, FALSE);
        if (g_pAppManager->GetClientExoApp()->GetAutoPaused())
        {
            g_pAppManager->GetClientExoApp()->SetAutoPaused(FALSE, 0);
        }
    }
}
// PC 0x00720B40 GOG 0x00720850 Xbox 0x00107700
void CSWGuiInGamePause::HandleInputEvent(int nEvent, int nState)
{
    if (nState != 0 && nEvent == GUIEVENT_A_BUTTON)
    {
        CSWMiniGame* pMiniGame = g_pAppManager->GetClientExoApp()->GetMiniGame();
        int nAttachType = CSWMiniGame::ATTACH_TRACK;
        if (pMiniGame != NULL)
            nAttachType = pMiniGame->m_nAttachType;
        if (nAttachType == CSWMiniGame::ATTACH_PLAYER_MODEL)
        {
            {
                CExoString sQuitSwoop("GBL_QUIT_SWOOP");
                g_pAppManager->GetServerExoApp()->GetGlobalVariableTable()->SetValueBoolean(sQuitSwoop, TRUE);
            }
            g_pAppManager->GetClientExoApp()->SetPausedByCombat(FALSE, CGuiInGame::PAUSE_REASON_INPUT, FALSE);
            g_pAppManager->GetClientExoApp()->SetAutoPaused(FALSE, 0);
            m_pManager->RemovePanel(this);
        }
    }
    CSWGuiPanel::HandleInputEvent(nEvent, nState);
}
// PC 0x00720C20 GOG 0x00720930 Xbox 0x001077B0
CSWGuiInGamePause::CSWGuiInGamePause(CSWGuiManager* pManager)
    : CSWGuiPanel(pManager)
{
#ifdef _XBOX
    StartLoadFromLayout("pause_x");
#else
    {
        CResRef cLayout("pause_p");
        StartLoadFromLayout(cLayout);
    }
#endif
    InitControl(m_lblPauseReason, "LBL_PAUSEREASON", TRUE);
    InitControl(m_lblPress, "LBL_PRESS", TRUE);
#ifndef _XBOX
    InitControl(m_btnUnpause, "BTN_UNPAUSE", TRUE);
#endif
#ifndef _XBOX
    m_bPositioned = 1;
#endif
    StopLoadFromLayout();

    m_nOriginalTop = m_cExtent.m_nTop;
    m_nOriginalLeft = m_cExtent.m_nLeft;

    CSWGuiTextParams* pPressParams = &m_lblPress.m_cText.m_cParams;
    CExoString sPress(pPressParams->m_sText);
    g_pTlkTable->ParseStr(sPress);
    pPressParams->SetText(sPress);
    m_lblPauseReason.m_cText.m_cParams.m_bPulsing = 1;
    pPressParams->m_bPulsing = 1;
#ifndef _XBOX
    m_btnUnpause.SetFocusable(FALSE);
    m_btnUnpause.AddEvent(GUIEVENT_A_BUTTON, this,
        (PFNGUIEVENT)&CSWGuiPanel::OnAButtonPressed);
    m_btnUnpause.AddEvent(
        GUIEVENT_A_BUTTON, this, (CSWGuiHandler)&CSWGuiInGamePause::OnUnpauseButtonPressed);
#endif
}

#ifdef _XBOX

void CSWGuiInGamePause::OnPanelAdded()  // Xbox 0x00107620
{
    CSWMiniGame* pMiniGame = g_pAppManager->GetClientExoApp()->GetMiniGame();
    if (pMiniGame != NULL)
    {
        int nAttachType = pMiniGame->m_nAttachType;
        if (nAttachType != CSWMiniGame::ATTACH_PLAYER_MODEL)
        {
            m_cExtent.m_nLeft = (m_pManager->m_nWidth - m_cExtent.m_nWidth) / 2;
            m_cExtent.m_nTop = (m_pManager->m_nHeight - m_cExtent.m_nHeight) / 2;
        }
        else
        {
            m_cExtent.m_nLeft = (m_pManager->m_nWidth - m_cExtent.m_nWidth) / 2;
            m_cExtent.m_nTop = (m_pManager->m_nHeight - m_cExtent.m_nHeight) / 2;
            m_lblPauseReason.m_cText.m_cParams.SetStrRef(STRREF_PAUSED);
            CExoString sPress =
                g_pAppManager->GetClientExoApp()->GetGUIString(STRREF_PRESS_TO_FORFEIT);
            g_pTlkTable->ParseStr(sPress);
            m_lblPress.m_cText.m_cParams.SetText(sPress);
        }
    }
    else
    {
        m_cExtent.m_nLeft = m_nOriginalLeft;
        m_cExtent.m_nTop = m_nOriginalTop;
    }
}

void CSWGuiInGamePause::Draw(float fElapsed)  // Xbox 0x001075A0
{
    if (g_pAppManager->GetClientExoApp()->GetCombatMode())
    {
        m_cExtent.m_nTop += g_pAppManager->GetClientExoApp()->GetInGameGui()->GetInterfaceOffset();
    }
    CSWGuiPanel::Draw(fElapsed);
    if (g_pAppManager->GetClientExoApp()->GetCombatMode())
    {
        m_cExtent.m_nTop -= g_pAppManager->GetClientExoApp()->GetInGameGui()->GetInterfaceOffset();
    }
}
#endif

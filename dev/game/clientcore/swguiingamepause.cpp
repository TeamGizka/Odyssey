#include "exobase.h"
#include "exoresman.h"
#include "exotlktable.h"
#include "appmanager.h"
#include "clientexoapp.h"
#include "guiingame.h"
#include "swguiingamepause.h"
#ifndef _XBOX
void CSWGuiInGamePause::Draw(float fElapsed)  // PC 0x006C00B0  Xbox 0x000F51B0
{
    return CSWGuiPanel::Draw(fElapsed);
}
#endif
void CSWGuiInGamePause::SetPauseReason(unsigned char nReason)  // PC 0x006C00C0  Xbox 0x000F4FD0
{
    int bShowPress = TRUE;
    unsigned long nStrRef;

    switch (nReason)
    {
#ifdef _XBOX
    case 1:
        nStrRef = 41895;
        bShowPress = FALSE;
        break;
    case 5:
        nStrRef = 42432;
        break;
    case 7:
        nStrRef = 42482;
        break;
    case 8:
        nStrRef = 42481;
        break;
    case 9:
        nStrRef = 42397;
        break;
    case 10:
        nStrRef = 42579;
        break;
#else
    case 1:
        nStrRef = 48212;
        bShowPress = FALSE;
        break;
    case 5:
        nStrRef = 42432;
        break;
    case 7:
        nStrRef = 42482;
        break;
    case 8:
        nStrRef = 42481;
        break;
    case 9:
        nStrRef = 42397;
        break;
    case 10:
        nStrRef = 48423;
        break;
    case 11:
        nStrRef = 49118;
        bShowPress = FALSE;
        break;
#endif
    default:
        nStrRef = 1508;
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
void CSWGuiInGamePause::OnPanelAdded()  // PC 0x006C02F0  Xbox 0x000F5230
{
    if (g_pAppManager->GetClientExoApp()->GetMiniGame() != NULL)
    {
        m_cExtent.m_nLeft = (m_pManager->m_nWidth - m_cExtent.m_nWidth) / 2;
        m_cExtent.m_nTop = (m_pManager->m_nHeight - m_cExtent.m_nHeight) / 2;
    }
    else
    {
        CClientExoApp* pClient = g_pAppManager->GetClientExoApp();
        pClient->GetInGameGui()->SetupPauseGuiExtent(&m_cExtent);
    }
    CSWGuiPanel::OnPanelAdded();
}
#endif
void CSWGuiInGamePause::OnUnpauseButtonPressed(CSWGuiControl* pControl)  // PC 0x006C0350
{
    if (pControl->m_bSelected != 0)
    {
        BOOL bPausedByCombat =
            g_pAppManager->GetClientExoApp()->GetPausedByCombat();
        g_pAppManager->GetClientExoApp()->SetPausedByCombat(bPausedByCombat == FALSE,
                                                          4, 0);
        if (g_pAppManager->GetClientExoApp()->GetAutoPaused() != 0)
        {
            g_pAppManager->GetClientExoApp()->SetAutoPaused(0, 0);
        }
    }
}
// PC 0x006C03B0  Xbox 0x000F5280
CSWGuiInGamePause::CSWGuiInGamePause(CSWGuiManager* pManager)
    : CSWGuiPanel(pManager)
{
#ifdef _XBOX
    StartLoadFromLayout("pause");
#else
    {
        CResRef cLayout("pause");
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
    m_btnUnpause.AddEvent(39, this,
        (PFNGUIEVENT)&CSWGuiPanel::OnAButtonPressed);
    m_btnUnpause.AddEvent(
        39, this, (CSWGuiHandler)&CSWGuiInGamePause::OnUnpauseButtonPressed);
#endif
}

#ifdef _XBOX
// PC 0x006C02F0  Xbox 0x000F5230
void CSWGuiInGamePause::OnPanelAdded()
{
    if (g_pAppManager->GetClientExoApp()->GetMiniGame() != NULL)
    {
        m_cExtent.m_nLeft = (m_pManager->m_nWidth - m_cExtent.m_nWidth) / 2;
        m_cExtent.m_nTop = (m_pManager->m_nHeight - m_cExtent.m_nHeight) / 2;
    }
    else
    {
        m_cExtent.m_nLeft = m_nOriginalLeft;
        m_cExtent.m_nTop = m_nOriginalTop;
    }
}
// PC 0x006C00B0  Xbox 0x000F51B0
void CSWGuiInGamePause::Draw(float fElapsed)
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

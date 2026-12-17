///////////////////////////////////////////////////////////////////////////////
//  cpanelmain.cpp
//
//  The game's interface manager and the panels of the main game screens.
///////////////////////////////////////////////////////////////////////////////

#include <windows.h>
#include <string.h>
#include "exobase.h"
#include "exoresman.h"
#include "cguimanager.h"
#include "cguifade.h"
#include "cpanelhelpbar.h"
#include "cinputtypemanager.h"
#include "cappbase.h"
#include "ccampaign.h"
#include "croom.h"

// PC 0x0055D780
CManagerWarriors::CManagerWarriors()
    : m_nHiddenInGameGUIs(0)
{
    m_nScreenWidth = 640;
    m_nScreenHeight = 480;
    m_pFade = NULL;
    m_pPanel84 = NULL;
    m_pPanel100 = NULL;
    m_pPanel120 = NULL;
    m_pPanel104 = NULL;
    m_pChapterScreen = NULL;
    m_pPanel96 = NULL;
    m_pPanel108 = NULL;
    m_pPanel128 = NULL;
    m_pPanel132 = NULL;
    m_pPanel112 = NULL;
    m_pPanel116 = NULL;
    m_pPanel124 = NULL;
    m_bGameSceneSaved = FALSE;
    m_pPanels = new CGuiPanel*[NUM_PANEL_TYPES];
    memset(m_pPanels, 0, sizeof(CGuiPanel*) * NUM_PANEL_TYPES);
    m_pInputTypeManager = NULL;
    m_pSavedRoom = NULL;
}

// PC 0x0055FBA0
CManagerWarriors::~CManagerWarriors()
{
    delete m_pFade;
    m_pFade = NULL;
    delete m_pPanel84;
    m_pPanel84 = NULL;
    delete m_pPanel100;
    m_pPanel100 = NULL;
    delete m_pPanel104;
    m_pPanel104 = NULL;
    delete m_pPanel120;
    m_pPanel120 = NULL;
    delete m_pChapterScreen;
    m_pChapterScreen = NULL;
    delete m_pPanel96;
    m_pPanel96 = NULL;
    delete m_pPanel108;
    m_pPanel108 = NULL;
    delete m_pPanel128;
    m_pPanel128 = NULL;
    delete m_pPanel132;
    m_pPanel132 = NULL;

    for (int nPanel = 0; nPanel < NUM_PANEL_TYPES; nPanel++)
    {
        delete m_pPanels[nPanel];
    }
    delete[] m_pPanels;
    m_pPanels = NULL;

    delete m_pInputTypeManager;
    m_pInputTypeManager = NULL;
    delete m_pSavedRoom;
    m_pSavedRoom = NULL;

    if (g_pExoResMan->Exists("SAVEIMAGE", RESTYPE_TGA, (unsigned int*)NULL))
    {
        g_pExoResMan->RemoveResourceDirectory("SCRATCH:");
    }
}

// PC 0x0055FD60
void CManagerWarriors::ClearPanelsTransition()
{
    int nPanel = 0;

    if (m_pPanel84)
    {
        delete m_pPanel84;
        m_pPanel84 = NULL;
    }
    if (m_pPanel100)
    {
        delete m_pPanel100;
        m_pPanel100 = NULL;
    }
    if (m_pPanel96)
    {
        delete m_pPanel96;
        m_pPanel96 = NULL;
    }
    if (m_pPanel108)
    {
        delete m_pPanel108;
        m_pPanel108 = NULL;
    }
    if (m_pPanel112)
    {
        delete m_pPanel112;
        m_pPanel112 = NULL;
    }
    if (m_pPanel116)
    {
        delete m_pPanel116;
        m_pPanel116 = NULL;
    }
    if (m_pPanel120)
    {
        delete m_pPanel120;
        m_pPanel120 = NULL;
    }
    if (m_pPanel124)
    {
        delete m_pPanel124;
        m_pPanel124 = NULL;
    }
    if (m_pPanel128)
    {
        delete m_pPanel128;
        m_pPanel128 = NULL;
    }
    if (m_pPanel132)
    {
        delete m_pPanel132;
        m_pPanel132 = NULL;
    }

    while (nPanel < m_lPanels.num)
    {
        CGuiPanel* pPanel = m_lPanels[nPanel];
        ePanelTypes nType = g_pAppBase->m_pGuiManager->GetPanelType(pPanel);
        if (nType != PANEL_LOADING_SCREEN && nType != 16 && nType != PANEL_NONE)
        {
            RemovePanel(pPanel);
            DeletePanel(pPanel);
            delete pPanel;
        }
        else
        {
            nPanel++;
        }
    }
}

// PC 0x0055D920
int CManagerWarriors::IsFadeDone()
{
    if (m_pFade)
    {
        return m_pFade->IsFadeDone();
    }
    return TRUE;
}

// PC 0x0055FEB0
void CManagerWarriors::EndFade()
{
    if (m_pFade)
    {
        m_pFade->SetToBeDeleted(FALSE);
        m_pFade = NULL;
        delete m_pInputTypeManager;
        m_pInputTypeManager = NULL;
        CAppBase* pAppBase = g_pAppBase;
        pAppBase->m_nFadeEndTime = g_pExoBase->m_pExoTimers->GetHighResolutionTimer();
    }
}

// PC 0x0055D9A0
void CManagerWarriors::InputEventPassThrough(int nEvent, int nParam)
{
    CCampaign* pCampaign = g_pAppBase->m_pCampaign;
    if (pCampaign == NULL || pCampaign->m_nHexGridSize <= 0)
    {
        return;
    }
    if (nEvent == 11 || nEvent == 0)
    {
        if (nParam > 0)
        {
            pCampaign->RunRegisteredScript();
        }
    }
    else if (nEvent == 2)
    {
        if (nParam > 0)
        {
            pCampaign->RunRegisteredScript();
        }
    }
}

// PC 0x00561680
void CManagerWarriors::DeletePanel(CGuiPanel* pPanel)
{
    DeletePanel(GetPanelType(pPanel));
}

// PC 0x00560500
void CManagerWarriors::SetHelpBarText(const CExoString& sText)
{
    CPanelHelpBar* pHelpBar = (CPanelHelpBar*)m_pPanels[PANEL_HELP_BAR];
    if (pHelpBar)
    {
        pHelpBar->SetHelpText(sText);
    }
}

// PC 0x00560520
void CManagerWarriors::SetHelpBarText(unsigned int nStrRef)
{
    CPanelHelpBar* pHelpBar = (CPanelHelpBar*)m_pPanels[PANEL_HELP_BAR];
    if (pHelpBar)
    {
        pHelpBar->SetHelpText(nStrRef);
    }
}

// PC 0x0055D840
void CManagerWarriors::SetFade(int bFadeIn, float fFadeStart, float fFadeLength, Vector vColor)
{
    if (m_pFade == NULL)
    {
        m_pFade = new CGuiFade(this);
        AddPanel(m_pFade, TRUE, TRUE);
        if (m_pInputTypeManager == NULL)
        {
            m_pInputTypeManager = new CInputTypeManager(INPUT_TYPE_GUI);
        }
    }
    m_pFade->SetFade(bFadeIn, fFadeStart, fFadeLength, vColor);
}

// PC 0x0055D9F0
CGuiPanel* CManagerWarriors::GetPanel(ePanelTypes nPanel)
{
    CGuiPanel* pPanel = NULL;
    if (nPanel != NUM_PANEL_TYPES)
    {
        pPanel = m_pPanels[nPanel];
    }
    return pPanel;
}

///////////////////////////////////////////////////////////////////////////////
//  cpaneloptions.cpp
//
//  The options panels: the main options list and its pages.
///////////////////////////////////////////////////////////////////////////////

#include <windows.h>
#include "exobase.h"
#include "exoresman.h"
#include "cguimanager.h"
#include "cpaneloptions.h"
#include "cpanelmenu.h"
#include "cpanelingameloop.h"
#include "cappbase.h"
#include "ccampaign.h"
#include "cgameoptions.h"
#include "vmachinecommands.h"

const unsigned int CPanelOptions::aButtonStrRefOptions[NUM_OPTIONS_BUTTONS] =
{
    0x84, 0x85, 0x95, 0x96, 0x97, 0x67D4, 0x3D5D
};

const unsigned int CPanelOptions::aDescStrRefOptions[NUM_OPTIONS_BUTTONS] =
{
    0x81, 0x82, 0x98, 0x99, 0x9A, 0x67E1, 0x81BC
};

int CPanelOptions::iLastKnownIndex = 0;

// PC 0x0056EF00
void CPanelOptions::OnBackButton(CGuiControl* pControl, long nParam)
{
    if (nParam == 1 || nParam == (long)&CGuiManager::m_MouseInfo)
    {
        g_pAppBase->m_pGuiManager->PlayGuiSound(1);
        g_pAppBase->m_pGuiManager->DeletePanel(PANEL_OPTIONS);
        if (g_pAppBase->m_pCampaign->m_pMiniGame == NULL)
        {
            if (!g_pAppBase->m_pGuiManager->m_bGameSceneSaved)
            {
                g_pAppBase->m_pGuiManager->NewPanel(PANEL_MENU, 0);
                g_pAppBase->m_pGuiManager->GetPanel(PANEL_MENU)->SetVisible(TRUE);
                ((CPanelMenu*)g_pAppBase->m_pGuiManager->GetPanel(PANEL_MENU))->ShowMenu(TRUE, 0.0f);
            }
        }
        else
        {
            if (g_pAppBase->m_pGuiManager->GetPanel(PANEL_PAUSED) != NULL)
            {
                g_pAppBase->m_pGuiManager->GetPanel(PANEL_PAUSED)->SetVisible(TRUE);
            }
            CGuiManager::m_MouseInfo.HideMouseCursor();
        }
    }
}

// PC 0x0056EFE0
void CPanelOptions::OnControlSelect(CGuiControl* pControl, long nParam)
{
    if (nParam > 0 && pControl->AsButton() != NULL)
    {
        if (pControl == &m_btnAccept)
        {
            if (m_pManager->AsWarriorsManager()->m_bGameSceneSaved)
            {
                m_lblDescription.m_cText.m_cParams.SetStrRef(0x15A2A);
            }
            else
            {
                m_lblDescription.m_cText.m_cParams.SetStrRef(0x1FC28);
            }
            return;
        }

        SetActiveControl(&m_lbOptions, FALSE);
        int nSelected = m_lbOptions.m_nSelectedItem;
        if (nSelected + 2 == NUM_OPTIONS_BUTTONS && !g_pAppBase->m_pGuiManager->m_bGameSceneSaved)
        {
            if (g_pAppBase->m_pCampaign->m_pMiniGame == NULL)
            {
                m_lblDescription.m_cText.m_cParams.SetStrRef(aDescStrRefOptions[nSelected + 1]);
            }
            else
            {
                m_lblDescription.m_cText.m_cParams.SetStrRef(0x1B243);
            }
        }
        else
        {
            m_lblDescription.m_cText.m_cParams.SetStrRef(aDescStrRefOptions[nSelected]);
        }
        iLastKnownIndex = nSelected;
    }
}

// TODO 0x0056F0E0 CPanelOptions::OnQuitConfirmation

// PC 0x00570740
void CPanelOptions::OnListUp(CGuiControl* pControl, long nParam)
{
    if (nParam == 1 || nParam == 3)
    {
        m_bPassInputToControl = FALSE;
        if (pControl == &m_btnAccept)
        {
            if (nParam == 1)
            {
                m_lbOptions.SetSelectedControl(m_lbOptions.GetNumItems() - 1, FALSE);
                SetActiveControl(&m_lbOptions, FALSE);
            }
        }
        else if (m_lbOptions.m_nSelectedItem == 0)
        {
            if (nParam == 1)
            {
                SetActiveControl(&m_btnAccept, FALSE);
            }
        }
        else
        {
            m_bPassInputToControl = TRUE;
        }
    }
}

// PC 0x005707C0
void CPanelOptions::OnListDown(CGuiControl* pControl, long nParam)
{
    if (nParam == -1 || nParam == -3)
    {
        m_bPassInputToControl = FALSE;
        if (pControl == &m_btnAccept)
        {
            if (nParam == -1)
            {
                m_lbOptions.SetSelectedControl(0, FALSE);
                SetActiveControl(&m_lbOptions, FALSE);
            }
        }
        else if (m_lbOptions.m_nSelectedItem == m_lbOptions.GetNumItems() - 1)
        {
            if (nParam == -1)
            {
                SetActiveControl(&m_btnAccept, FALSE);
            }
        }
        else
        {
            m_bPassInputToControl = TRUE;
        }
    }
}

// PC 0x00570840
CPanelOptions::~CPanelOptions()
{
    g_pAppBase->m_pGameOptions->SaveToDisk();
    if (m_pManager->AsWarriorsManager()->m_bGameSceneSaved &&
        m_pManager->AsWarriorsManager()->GetPanel(PANEL_HELP_BAR)->m_cEventScheduler.GetNumPendingEvents() == 0)
    {
        m_pManager->AsWarriorsManager()->GetPanel(PANEL_HELP_BAR)->m_cEventScheduler.AddEventFade(0.0f, 1.0f, 0.05f, 0.5f, 0.0f, GUI_EVENT_TYPE_APPEND);
    }
}

// TODO 0x00573240 CPanelOptions::OnSelectButton (L579 L611)

// PC 0x00574530
CPanelOptions::CPanelOptions(CManagerWarriors* pManager)
    : CGuiPanel(pManager)
{
    CGuiExtent cExtent;
    CExoArrayList<CGuiControl*> lButtons;

    StartLoadFromLayout("lti_options");
    PFNGUIEVENT pBackHandler;
    if (m_pManager->AsWarriorsManager()->m_bGameSceneSaved)
    {
        pBackHandler = (PFNGUIEVENT)&CPanelInGameLoop::OnBackButton;
    }
    else
    {
        pBackHandler = (PFNGUIEVENT)&CPanelOptions::OnBackButton;
    }
    InitControl(m_btnBack, "ButtonBack", TRUE);
    if (g_pAppBase->m_pGuiManager->m_bGameSceneSaved)
    {
        m_btnBack.AsButton()->m_cText.m_cParams.SetStrRef(0x1C236);
    }
    m_btnBack.AddEvent(GUIEVENT_ACTIVATE, this, pBackHandler);
    m_btnBack.AddEvent(GUIEVENT_SELECT, this, pBackHandler);
    m_btnBack.AddEvent(GUIEVENT_ACTIVE_ON, this, (PFNGUIEVENT)&CPanelOptions::OnControlSelect);
    m_btnBack.AddEvent(GUIEVENT_ACTIVE_OFF, this, (PFNGUIEVENT)&CPanelOptions::OnExit);
    AddEvent(GUIEVENT_UP, this, (PFNGUIEVENT)&CPanelOptions::OnListUp);
    AddEvent(GUIEVENT_DOWN, this, (PFNGUIEVENT)&CPanelOptions::OnListDown);
    AddEvent(GUIEVENT_MOUSE_MIDDLE_DOWN, this, pBackHandler);

    if (pManager->AsWarriorsManager()->m_bGameSceneSaved)
    {
        pManager->AsWarriorsManager()->GetPanel(PANEL_HELP_BAR)->m_cEventScheduler.AddEventFade(1.0f, 0.0f, 0.05f, 0.5f, 0.0f, GUI_EVENT_TYPE_APPEND);
    }
    else if (pManager->AsWarriorsManager()->GetPanel(PANEL_HELP_BAR) == NULL)
    {
        pManager->AsWarriorsManager()->NewPanel(PANEL_HELP_BAR, 0);
        pManager->AsWarriorsManager()->GetPanel(PANEL_HELP_BAR)->SetAlpha(0.0f);
    }

    AddEvent(GUIEVENT_BACK, this, (PFNGUIEVENT)&CPanelOptions::OnBackButton);
    AddEvent(GUIEVENT_CANCEL, this, (PFNGUIEVENT)&CPanelOptions::OnBackButton);
    if (!g_pAppBase->m_pGuiManager->m_bGameSceneSaved)
    {
        AddEvent(GUIEVENT_MOUSE_CLICK, this, (PFNGUIEVENT)&CPanelOptions::OnBackButton);
        InitControl(m_lblTitle, "TitleLabel", TRUE);
    }

    if (g_nE3Num == BUILDTYPE_E3)
    {
        m_pBackground->m_cParams.SetFillImage("ui_mm_optbke3");
    }
    else
    {
        InitControl(m_lblDescription, "OptionsDescLabel", TRUE);
        InitControl(m_lbOptions, "OptionsListBox", TRUE);
        m_lbOptions.m_bLooping = FALSE;
        InitControl(m_lblLegend, "Llegend", TRUE);
        InitControl(m_lblOptions, "Lopt", TRUE);
    }
    StopLoadFromLayout();

    if (g_nE3Num != BUILDTYPE_E3)
    {
        SetActiveControl(&m_lbOptions, FALSE);
        cExtent = m_lbOptions.m_cItemExtent;
        CGuiControl* pProto = m_lbOptions.m_pProtoItem;
        lButtons.SetSize(NUM_OPTIONS_BUTTONS_SHOWN);

        int nButton = 0;
        for (int nOption = 0; nButton < NUM_OPTIONS_BUTTONS_SHOWN; nOption++)
        {
            unsigned int nStrRef = aButtonStrRefOptions[nOption];
            if (nStrRef == 0x67D4 && !g_pAppBase->m_pGuiManager->m_bGameSceneSaved &&
                g_pAppBase->m_pCampaign->m_pMiniGame == NULL)
            {
                continue;
            }
            if (nStrRef == 0x3D5D && (g_pAppBase->m_pGuiManager->m_bGameSceneSaved == TRUE ||
                g_pAppBase->m_pCampaign->m_pMiniGame != NULL))
            {
                continue;
            }

            CGuiButton* pButton = new CGuiButton();
            pButton->Initialize(cExtent, (CGuiButton*)pProto);
            pButton->m_cText.m_cParams.SetStrRef(aButtonStrRefOptions[nOption]);
            cExtent.m_nHeight = 25;
            pButton->SetExtent(cExtent);
            if (g_bKiosk)
            {
                if (aButtonStrRefOptions[nOption] == 0x67D4)
                {
                    pButton->AddEvent(GUIEVENT_ACTIVATE, this, (PFNGUIEVENT)&CPanelOptions::OnSelectButton);
                }
                else
                {
                    pButton->m_cEventScheduler.AddEventFade(1.0f, 0.3f, 1.0f, 0.0f, 0.0f, GUI_EVENT_TYPE_APPEND);
                }
                pButton->AddEvent(GUIEVENT_ACTIVE_ON, this, (PFNGUIEVENT)&CPanelOptions::OnControlSelect);
            }
            else
            {
                pButton->AddEvent(GUIEVENT_ACTIVATE, this, (PFNGUIEVENT)&CPanelOptions::OnSelectButton);
                pButton->AddEvent(GUIEVENT_ACTIVE_ON, this, (PFNGUIEVENT)&CPanelOptions::OnControlSelect);
                pButton->AddEvent(GUIEVENT_SELECT, this, (PFNGUIEVENT)&CPanelOptions::OnSelectButton);
            }
            pButton->m_cText.m_cParams.SetAlignment((pButton->m_cText.m_cParams.m_nAlignment & 7) | 0x10);
            lButtons[nButton] = pButton;
            nButton++;
            if (g_nE3Num == BUILDTYPE_E3 && aButtonStrRefOptions[nOption] != 0x67D4)
            {
                pButton->m_cText.m_cParams.SetColor(Vector(0.5f, 0.5f, 0.5f));
            }
        }
        m_lbOptions.AddControls(lButtons, TRUE, FALSE, FALSE, TRUE);
        m_lbOptions.SetSelectedControl(iLastKnownIndex, FALSE);
    }
    CGuiManager::m_MouseInfo.ShowMouseCursor();
}

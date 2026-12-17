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
#include "../CommonInclude/exotlktable.h"
#include "cguimessagebox.h"
#include "../Aurora/aurora.h"
#include "../exosound/exosound.h"
#include "../CommonInclude/Lti/SettingsSerializer.h"
#include <stdlib.h>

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

const unsigned int CPanelOptionsAudio::aButtonStrRefLabels[NUM_AUDIO_OPTIONS] =
{
    0x87, 0x88, 0x89, 0x8A, 0x1FBFF
};

const unsigned int CPanelOptionsAudio::aButtonStrRefDescriptions[NUM_AUDIO_OPTIONS] =
{
    0x8B, 0x8C, 0x8D, 0x8E, 0x1FC03
};

// PC 0x0056F2C0
void CPanelOptionsAudio::OnEnter(CGuiControl* pControl, long nParam)
{
    if (pControl == &m_btnAccept)
    {
        m_lblDescription.m_cText.m_cParams.SetStrRef(0x1FC42);
        m_lblArrowLeft.m_bEnabled = FALSE;
        m_lblArrowRight.m_bEnabled = FALSE;
        m_lbSliders.SetSelectedControl(-1, FALSE);
        return;
    }
    if (pControl == &m_btnCancel)
    {
        m_lblDescription.m_cText.m_cParams.SetStrRef(0x1FC2F);
        m_lblArrowLeft.m_bEnabled = FALSE;
        m_lblArrowRight.m_bEnabled = FALSE;
        m_lbSliders.SetSelectedControl(-1, FALSE);
        return;
    }
    if (pControl == &m_btnDefault)
    {
        m_lblDescription.m_cText.m_cParams.SetStrRef(0x1FC43);
        m_lblArrowLeft.m_bEnabled = FALSE;
        m_lblArrowRight.m_bEnabled = FALSE;
        m_lbSliders.SetSelectedControl(-1, FALSE);
        return;
    }

    CGuiListBox* pList;
    if (pControl->AsListBox() != NULL)
    {
        pList = pControl->AsListBox();
    }
    else
    {
        pList = pControl->m_pParent->AsCGuiListBox();
    }
    CGuiListBox* pOther = (pList == &m_lbLabels) ? &m_lbSliders : &m_lbLabels;
    int nSelected = pList->m_nSelectedItem;
    pOther->SetSelectedControl(nSelected, FALSE);
    SetActiveControl(&m_lbLabels, FALSE);
    if (pControl->AsLabelHilight() != NULL)
    {
        m_lblDescription.m_cText.m_cParams.SetStrRef(aButtonStrRefDescriptions[nSelected]);
        CGuiExtent cExtent = m_lblArrowLeft.m_cExtent;
        CGuiExtent cSliderExtent = m_lbSliders.GetControl(nSelected)->m_cExtent;
        cSliderExtent.m_nLeft += m_lbSliders.m_cExtent.m_nLeft;
        cSliderExtent.m_nTop += m_lbSliders.m_cExtent.m_nTop;
        cExtent.m_nLeft = cSliderExtent.m_nLeft - cExtent.m_nWidth;
        cExtent.m_nTop = cSliderExtent.m_nTop;
        CGuiLabel* pArrow = &m_lblArrowLeft;
        pArrow->SetExtent(cExtent);
        pArrow->m_bEnabled = TRUE;
        cExtent.m_nLeft = cSliderExtent.m_nLeft + cSliderExtent.m_nWidth;
        pArrow = &m_lblArrowRight;
        pArrow->SetExtent(cExtent);
        pArrow->m_bEnabled = TRUE;
    }
}

// PC 0x0056F440
void CPanelOptionsAudio::OnScrollVal(CGuiControl* pControl, long nParam)
{
    pControl->AsSlider();
    int nValue = nParam * 100 / 100;
    int nSelected = m_lbLabels.m_nSelectedItem;
    CGuiLabelHilight* pLabel = m_lbLabels.GetControl(nSelected)->AsLabelHilight();
    g_pExoBase->m_pTlkTable->SetCustomToken(0, CExoString(nValue));
    pLabel->m_cText.m_cParams.SetStrRef(aButtonStrRefLabels[nSelected]);
    switch (pLabel->m_cText.m_cParams.m_nStrRef)
    {
        case 0x87:
            g_pExoSound->SetSoundFXVolume((float)nParam / 100.0f);
            break;
        case 0x88:
            g_pExoSound->SetMusicVolume((float)nParam / 100.0f);
            break;
        case 0x89:
            g_pExoSound->SetSliderVolume((float)nParam / 100.0f);
            break;
        case 0x8A:
            g_pExoSound->SetVoiceVolume((float)nParam / 100.0f);
            break;
    }
    g_pExoSound->SetSliderVolume((float)nParam / 100.0f);
}

// PC 0x0056F5B0
void CPanelOptionsAudio::OnExitNoSave(CGuiControl* pControl, long nParam)
{
    g_pExoSound->SetVoiceVolume((float)g_pAppBase->m_pGameOptions->m_nVoiceVolume / 100.0f);
    g_pExoSound->SetSoundFXVolume((float)g_pAppBase->m_pGameOptions->m_nSoundFXVolume / 100.0f);
    g_pExoSound->SetMusicVolume((float)g_pAppBase->m_pGameOptions->m_nMusicVolume / 100.0f);
    g_pAppBase->m_pGuiManager->DeletePanel(PANEL_OPTIONS_AUDIO);
    g_pAppBase->m_pGuiManager->DeletePanel(PANEL_CONFIRMATION);
    if (!g_pAppBase->m_pGuiManager->m_bGameSceneSaved)
    {
        g_pAppBase->m_pGuiManager->NewPanel(PANEL_OPTIONS, 0);
    }
}

// PC 0x00570990
void CPanelOptionsAudio::OnListUp(CGuiControl* pControl, long nParam)
{
    if (nParam == 1 || nParam == 3)
    {
        if (m_pActiveControl != NULL && m_pActiveControl->AsCGuiListBox() != NULL)
        {
            m_bPassInputToControl = FALSE;
            if (m_lbLabels.m_nSelectedItem == 0)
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
        else if (nParam == 1)
        {
            m_lbLabels.SetSelectedControl(m_lbLabels.GetNumItems() - 1, TRUE);
            SetActiveControl(&m_lbLabels, FALSE);
        }
    }
}

// PC 0x00570A20
void CPanelOptionsAudio::OnListDown(CGuiControl* pControl, long nParam)
{
    if (nParam == -1 || nParam == -3)
    {
        if (m_pActiveControl != NULL && m_pActiveControl->AsCGuiListBox() != NULL)
        {
            m_bPassInputToControl = FALSE;
            if (m_lbLabels.m_nSelectedItem == m_lbLabels.GetNumItems() - 1)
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
        else if (nParam == -1)
        {
            m_lbLabels.SetSelectedControl(0, TRUE);
            SetActiveControl(&m_lbLabels, FALSE);
        }
    }
}

//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
// PC 0x00570AB0
void CPanelOptionsAudio::AdjustSlider(int nAmount, CGuiControl* pLabelControl, CGuiControl* pSliderControl)
{
    CExoString sValue;
    if (pLabelControl->AsLabelHilight() != NULL && pSliderControl->AsSlider() != NULL)
    {
        CGuiLabelHilight* pLabel = pLabelControl->AsLabelHilight();
        CGuiSlider* pSlider = pSliderControl->AsSlider();
        int nIndex;
        for (nIndex = 0; nIndex < m_lbSliders.GetNumItems(); nIndex++)
        {
            if (m_lbSliders.GetControl(nIndex) == pSliderControl)
            {
                break;
            }
        }
        EXOASSERT(nIndex < m_lbSliders.GetNumItems());
        pSlider->SetCurValue(pSlider->m_nCurValue + nAmount);
        sValue = CExoString(pSlider->m_nCurValue * 100 / 100);
        g_pExoBase->m_pTlkTable->SetCustomToken(0, sValue);
        pLabel->m_cText.m_cParams.SetStrRef(aButtonStrRefLabels[nIndex]);
        switch (pLabel->m_cText.m_cParams.m_nStrRef)
        {
            case 0x87:
                g_pExoSound->SetSoundFXVolume((float)pSlider->GetCurValue() / 100.0f);
                break;
            case 0x88:
                g_pExoSound->SetMusicVolume((float)pSlider->GetCurValue() / 100.0f);
                break;
            case 0x89:
                g_pExoSound->SetSliderVolume((float)pSlider->GetCurValue() / 100.0f);
                break;
            case 0x8A:
                g_pExoSound->SetVoiceVolume((float)pSlider->GetCurValue() / 100.0f);
                break;
        }
        g_pExoSound->SetSliderVolume((float)pSlider->GetCurValue() / 100.0f);
        if (pSlider->m_nCurValue * 100 % 5 == 0)
        {
            g_pAppBase->m_pGuiManager->PlayGuiSound(12);
        }
    }
}

// PC 0x00570D20
void CPanelOptionsAudio::OnResetSlider(CGuiControl* pControl, long nParam)
{
    int nDefault = 0;
    for (int nIndex = 0; nIndex < m_lbSliders.GetNumItems(); nIndex++)
    {
        switch (m_lbLabels.GetControl(nIndex)->AsLabelHilight()->m_cText.m_cParams.m_nStrRef)
        {
            case 0x87:
                nDefault = 80;
                break;
            case 0x88:
                nDefault = 80;
                break;
            case 0x89:
                nDefault = 80;
                break;
            case 0x8A:
                nDefault = 80;
                break;
            case 0x1FBFF:
                nDefault = 1;
                break;
        }
        if (m_lbSliders.GetControl(nIndex)->AsSlider() != NULL)
        {
            int nCurValue = m_lbSliders.GetControl(nIndex)->AsSlider()->m_nCurValue;
            AdjustSlider(nDefault - nCurValue, m_lbLabels.GetControl(nIndex), m_lbSliders.GetControl(nIndex));
        }
        else
        {
            m_lbSliders.GetControl(nIndex)->AsLabel()->m_cText.m_cParams.SetStrRef(nParam ? STRREF_OPTION_ON : STRREF_OPTION_OFF);
        }
    }
}

// PC 0x00570E20
void CPanelOptionsAudio::OnRight(CGuiControl* pControl, long nParam)
{
    static int nTimeBuffer = 0;
    CGuiControl* pActive = m_pActiveControl;
    if (pActive != NULL && pActive->AsListBox() != NULL)
    {
        if (nParam == 1 || nParam == 3)
        {
            CGuiLabel* pLabel = m_lbLabels.GetSelectedControl()->AsLabel();
            if (pLabel != NULL)
            {
                if (pLabel->m_cText.m_cParams.m_nStrRef == 0x1FBFF)
                {
                    if (nParam == 1)
                    {
                        CGuiTextParams* pParams = &((CGuiLabel*)m_lbSliders.GetControl(m_lbLabels.m_nSelectedItem))->m_cText.m_cParams;
                        if (pParams->m_nStrRef == STRREF_OPTION_ON)
                        {
                            pParams->SetStrRef(STRREF_OPTION_OFF);
                        }
                        else
                        {
                            pParams->SetStrRef(STRREF_OPTION_ON);
                        }
                    }
                    return;
                }
                if (nParam == 3)
                {
                    if (nTimeBuffer >= 5)
                    {
                        nTimeBuffer = 0;
                    }
                    else
                    {
                        nTimeBuffer++;
                        return;
                    }
                }
                AdjustSlider(1, m_lbLabels.GetSelectedControl(), m_lbSliders.GetControl(m_lbLabels.m_nSelectedItem));
            }
        }
    }
}

// PC 0x00570F20
void CPanelOptionsAudio::OnLeft(CGuiControl* pControl, long nParam)
{
    static int nTimeBuffer = 0;
    CGuiControl* pActive = m_pActiveControl;
    if (pActive != NULL && pActive->AsListBox() != NULL)
    {
        if (nParam < 0)
        {
            nParam = -nParam;
        }
        if (nParam == 1 || nParam == 3)
        {
            CGuiLabel* pLabel = m_lbLabels.GetSelectedControl()->AsLabel();
            if (pLabel != NULL)
            {
                if (pLabel->m_cText.m_cParams.m_nStrRef == 0x1FBFF)
                {
                    if (nParam == 1)
                    {
                        CGuiTextParams* pParams = &((CGuiLabel*)m_lbSliders.GetControl(m_lbLabels.m_nSelectedItem))->m_cText.m_cParams;
                        if (pParams->m_nStrRef == STRREF_OPTION_ON)
                        {
                            pParams->SetStrRef(STRREF_OPTION_OFF);
                        }
                        else
                        {
                            pParams->SetStrRef(STRREF_OPTION_ON);
                        }
                    }
                    return;
                }
                if (nParam == 3)
                {
                    if (nTimeBuffer >= 5)
                    {
                        nTimeBuffer = 0;
                    }
                    else
                    {
                        nTimeBuffer++;
                        return;
                    }
                }
                AdjustSlider(-1, m_lbLabels.GetSelectedControl(), m_lbSliders.GetControl(m_lbLabels.m_nSelectedItem));
            }
        }
    }
}

//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
// PC 0x00571020
void CPanelOptionsAudio::ConfirmSaveChanges()
{
    int bChanged = FALSE;
    for (int nIndex = 0; nIndex < m_lbSliders.GetNumItems(); nIndex++)
    {
        if (bChanged)
        {
            break;
        }
        unsigned int nValue;
        if (m_lbSliders.GetControl(nIndex)->AsLabel() != NULL)
        {
            nValue = m_lbSliders.GetControl(nIndex)->AsLabel()->m_cText.m_cParams.m_nStrRef == STRREF_OPTION_ON;
        }
        else
        {
            nValue = m_lbSliders.GetControl(nIndex)->AsSlider()->m_nCurValue;
        }
        switch (m_lbLabels.GetControl(nIndex)->AsLabelHilight()->m_cText.m_cParams.m_nStrRef)
        {
            case 0x87:
                if (g_pAppBase->m_pGameOptions->m_nSoundFXVolume != nValue)
                {
                    bChanged = TRUE;
                }
                break;
            case 0x88:
                if (g_pAppBase->m_pGameOptions->m_nMusicVolume != nValue)
                {
                    bChanged = TRUE;
                }
                break;
            case 0x89:
                if (g_pAppBase->m_pGameOptions->m_nMovieVolume != nValue)
                {
                    bChanged = TRUE;
                }
                break;
            case 0x8A:
                if (g_pAppBase->m_pGameOptions->m_nVoiceVolume != nValue)
                {
                    bChanged = TRUE;
                }
                break;
            case 0x1FBFF:
                if ((unsigned int)EnvironmentalFXEnabled != (nValue != 0))
                {
                    bChanged = TRUE;
                }
                break;
        }
    }
    if (bChanged)
    {
        g_pAppBase->m_pGuiManager->NewPanel(PANEL_CONFIRMATION, 0);
        CPanelConfirmation* pConfirm = (CPanelConfirmation*)g_pAppBase->m_pGuiManager->GetPanel(PANEL_CONFIRMATION);
        EXOASSERT(pConfirm);
        pConfirm->SetTextLabel(0x1FCB7);
        pConfirm->m_btnYes.m_cText.m_cParams.SetStrRef(0x8980);
        pConfirm->m_btnNo.m_cText.m_cParams.SetStrRef(0x8981);
        pConfirm->m_btnYes.AddEvent(GUIEVENT_ACTIVATE, this, (PFNGUIEVENT)&CPanelOptionsAudio::OnExitNoSave);
        pConfirm->m_btnYes.AddEvent(GUIEVENT_SELECT, this, (PFNGUIEVENT)&CPanelOptionsAudio::OnExitNoSave);
    }
    else
    {
        g_pAppBase->m_pGuiManager->DeletePanel(PANEL_OPTIONS_AUDIO);
        if (!g_pAppBase->m_pGuiManager->m_bGameSceneSaved)
        {
            g_pAppBase->m_pGuiManager->NewPanel(PANEL_OPTIONS, 0);
        }
    }
}

// PC 0x00571210
void CPanelOptionsAudio::WriteOptions()
{
    for (int nIndex = 0; nIndex < m_lbSliders.GetNumItems(); nIndex++)
    {
        unsigned int nValue;
        if (aButtonStrRefLabels[nIndex] == 0x1FBFF)
        {
            nValue = m_lbSliders.GetControl(nIndex)->AsLabel()->m_cText.m_cParams.m_nStrRef == STRREF_OPTION_ON;
        }
        else
        {
            nValue = m_lbSliders.GetControl(nIndex)->AsSlider()->m_nCurValue;
        }
        switch (m_lbLabels.GetControl(nIndex)->AsLabelHilight()->m_cText.m_cParams.m_nStrRef)
        {
            case 0x87:
                g_pAppBase->m_pGameOptions->m_nSoundFXVolume = nValue;
                break;
            case 0x88:
                g_pAppBase->m_pGameOptions->m_nMusicVolume = nValue;
                break;
            case 0x89:
                g_pAppBase->m_pGameOptions->m_nMovieVolume = nValue;
                break;
            case 0x8A:
                g_pAppBase->m_pGameOptions->m_nVoiceVolume = nValue;
                break;
            case 0x1FBFF:
                EnvironmentalFXEnabled = nValue != 0;
                SettingsSerializer::WriteSetting("Sound", "EnviroFX", nValue, false);
                break;
        }
    }
}

// PC 0x005736A0
void CPanelOptionsAudio::OnCancelButton(CGuiControl* pControl, long nParam)
{
    if (nParam == 1 || nParam == (long)&CGuiManager::m_MouseInfo)
    {
        m_pManager->AsWarriorsManager()->PlayGuiSound(1);
        ConfirmSaveChanges();
    }
}

// PC 0x005736D0
void CPanelOptionsAudio::OnSaveAndExit(CGuiControl* pControl, long nParam)
{
    WriteOptions();
    g_pAppBase->m_pGuiManager->DeletePanel(PANEL_OPTIONS_AUDIO);
    g_pAppBase->m_pGuiManager->DeletePanel(PANEL_CONFIRMATION);
    if (!g_pAppBase->m_pGuiManager->m_bGameSceneSaved)
    {
        g_pAppBase->m_pGuiManager->NewPanel(PANEL_OPTIONS, 0);
    }
}

// PC 0x00574BB0
void CPanelOptionsAudio::OnBackButton(CGuiControl* pControl, long nParam)
{
    if (nParam == 1 || nParam == (long)&CGuiManager::m_MouseInfo)
    {
        m_pManager->AsWarriorsManager()->PlayGuiSound(0);
        OnSaveAndExit(pControl, nParam);
    }
}

// PC 0x00575650
CPanelOptionsAudio::CPanelOptionsAudio(CManagerWarriors* pManager)
    : CGuiPanel(pManager)
{
    CExoString sValue;
    CGuiExtent cLabelExtent;
    CGuiExtent cSliderExtent;
    CExoArrayList<CGuiControl*> lLabels;
    CExoArrayList<CGuiControl*> lSliders;

    StartLoadFromLayout("lti_opt_audio");
    InitControl(m_btnAccept, "ButtonAccept", TRUE);
    InitControl(m_btnCancel, "ButtonCancel", TRUE);
    InitControl(m_btnDefault, "ButtonDefault", TRUE);
    InitControl(m_lblArrowLeft, "ArrowLeft", TRUE);
    InitControl(m_lblArrowRight, "ArrowRight", TRUE);
    InitControl(m_lbLabels, "ListBoxLabels", TRUE);
    InitControl(m_lbSliders, "ListBoxSliders", TRUE);
    m_btnAccept.AddEvent(GUIEVENT_ACTIVATE, this, (PFNGUIEVENT)&CPanelOptionsAudio::OnBackButton);
    m_btnAccept.AddEvent(GUIEVENT_SELECT, this, (PFNGUIEVENT)&CPanelOptionsAudio::OnBackButton);
    m_btnAccept.AddEvent(GUIEVENT_ACTIVE_ON, this, (PFNGUIEVENT)&CPanelOptionsAudio::OnEnter);
    m_btnCancel.AddEvent(GUIEVENT_ACTIVATE, this, (PFNGUIEVENT)&CPanelOptionsAudio::OnCancelButton);
    m_btnCancel.AddEvent(GUIEVENT_SELECT, this, (PFNGUIEVENT)&CPanelOptionsAudio::OnCancelButton);
    m_btnCancel.AddEvent(GUIEVENT_ACTIVE_ON, this, (PFNGUIEVENT)&CPanelOptionsAudio::OnEnter);
    m_btnDefault.AddEvent(GUIEVENT_ACTIVATE, this, (PFNGUIEVENT)&CPanelOptionsAudio::OnResetSlider);
    m_btnDefault.AddEvent(GUIEVENT_SELECT, this, (PFNGUIEVENT)&CPanelOptionsAudio::OnResetSlider);
    m_btnDefault.AddEvent(GUIEVENT_ACTIVE_ON, this, (PFNGUIEVENT)&CPanelOptionsAudio::OnEnter);
    m_lblArrowLeft.m_bIgnoreMouse = FALSE;
    m_lblArrowLeft.m_bMouseClicks = TRUE;
    m_lblArrowLeft.m_bEnabled = FALSE;
    m_lblArrowLeft.AddEvent(GUIEVENT_NONE, this, (PFNGUIEVENT)&CPanelOptionsAudio::OnLeft);
    m_lblArrowLeft.AddEvent(GUIEVENT_ACTIVE_ON, this, (PFNGUIEVENT)&CPanelOptionsAudio::OnEnter);
    m_lblArrowRight.m_bIgnoreMouse = FALSE;
    m_lblArrowRight.m_bMouseClicks = TRUE;
    m_lblArrowRight.m_bEnabled = FALSE;
    m_lblArrowRight.AddEvent(GUIEVENT_NONE, this, (PFNGUIEVENT)&CPanelOptionsAudio::OnRight);
    m_lblArrowRight.AddEvent(GUIEVENT_ACTIVE_ON, this, (PFNGUIEVENT)&CPanelOptionsAudio::OnEnter);
    m_lbLabels.m_bLooping = FALSE;
    AddEvent(GUIEVENT_UP, this, (PFNGUIEVENT)&CPanelOptionsAudio::OnListUp);
    AddEvent(GUIEVENT_DOWN, this, (PFNGUIEVENT)&CPanelOptionsAudio::OnListDown);
    AddEvent(GUIEVENT_LEFT, this, (PFNGUIEVENT)&CPanelOptionsAudio::OnLeft);
    AddEvent(GUIEVENT_RIGHT, this, (PFNGUIEVENT)&CPanelOptionsAudio::OnRight);
    AddEvent(GUIEVENT_BACK, this, (PFNGUIEVENT)&CPanelOptionsAudio::OnCancelButton);
    AddEvent(GUIEVENT_MOUSE_MIDDLE_DOWN, this, (PFNGUIEVENT)&CPanelOptionsAudio::OnCancelButton);
    InitControl(m_lblTitle, "TitleLabel", TRUE);
    InitControl(m_lblDescription, "LabelDesc", TRUE);
    InitControl(m_lblLegend, "LabelLegend", TRUE);
    StopLoadFromLayout();

    SetActiveControl(&m_lbLabels, FALSE);
    cLabelExtent = m_lbLabels.m_cItemExtent;
    CGuiControl* pLabelProto = m_lbLabels.m_pProtoItem;
    cSliderExtent = m_lbSliders.m_cItemExtent;
    CGuiControl* pSliderProto = m_lbSliders.m_pProtoItem;
    int nPadding = m_lbSliders.m_nPadding;
    lLabels.SetSize(NUM_AUDIO_OPTIONS);
    lSliders.SetSize(NUM_AUDIO_OPTIONS);

    for (int nIndex = 0; nIndex < NUM_AUDIO_OPTIONS; nIndex++)
    {
        CGuiLabel* pLabel = new CGuiLabelHilight();
        CGuiSlider* pSlider;
        if (aButtonStrRefLabels[nIndex] == 0x1FBFF)
        {
            pSlider = NULL;
        }
        else
        {
            pSlider = new CGuiSlider();
        }
        pLabel->Initialize(cLabelExtent, (CGuiLabel*)pLabelProto);
        pLabel->m_cText.m_cParams.SetAlignment((pLabel->m_cText.m_cParams.m_nAlignment & 7) | 0x10);
        if (pSlider != NULL)
        {
            pSlider->Initialize(cSliderExtent, (CGuiSlider*)pSliderProto);
            pSlider->SetMaxValue(100);
            switch (aButtonStrRefLabels[nIndex])
            {
                case 0x87:
                    pSlider->SetCurValue(g_pAppBase->m_pGameOptions->m_nSoundFXVolume);
                    break;
                case 0x88:
                    pSlider->SetCurValue(g_pAppBase->m_pGameOptions->m_nMusicVolume);
                    break;
                case 0x89:
                    pSlider->SetCurValue(g_pAppBase->m_pGameOptions->m_nMovieVolume);
                    break;
                case 0x8A:
                    pSlider->SetCurValue(g_pAppBase->m_pGameOptions->m_nVoiceVolume);
                    break;
            }
            sValue = CExoString(pSlider->m_nCurValue * 100 / 100);
            g_pExoBase->m_pTlkTable->SetCustomToken(0, sValue);
        }
        else if (aButtonStrRefLabels[nIndex] == 0x1FBFF)
        {
            CGuiLabel* pToggle = new CGuiLabel();
            CGuiExtent cToggleExtent = pSliderProto->m_cExtent;
            cToggleExtent.m_nTop = cLabelExtent.m_nTop;
            cToggleExtent.m_nHeight = 25;
            pToggle->Initialize(cToggleExtent, CGuiTextParams(),
                                CGuiBorderParams(CResRef(), CResRef(), CResRef(), 2, 0, 1.0f, Vector(1.0f, 1.0f, 1.0f), 0));
            pToggle->m_cText.m_cParams.SetStrRef(EnvironmentalFXEnabled ? STRREF_OPTION_ON : STRREF_OPTION_OFF);
            pToggle->m_cText.m_cParams.SetAlignment(0x12);
            pToggle->AddEvent(GUIEVENT_ACTIVE_ON, this, (PFNGUIEVENT)&CPanelOptionsAudio::OnEnter);
            lSliders[nIndex] = pToggle;
        }
        pLabel->m_cText.m_cParams.SetStrRef(aButtonStrRefLabels[nIndex]);
        cLabelExtent.m_nHeight = 25;
        pLabel->SetExtent(cLabelExtent);
        pLabel->AddEvent(GUIEVENT_ACTIVE_ON, this, (PFNGUIEVENT)&CPanelOptionsAudio::OnEnter);
        lLabels[nIndex] = pLabel;
        if (pSlider != NULL)
        {
            cSliderExtent.m_nHeight = cLabelExtent.m_nHeight - nPadding;
            pSlider->SetExtent(cSliderExtent);
            pSlider->AddEvent(GUIEVENT_ACTIVE_ON, this, (PFNGUIEVENT)&CPanelOptionsAudio::OnEnter);
            pSlider->AddEvent(GUIEVENT_SLIDER_CHANGED, this, (PFNGUIEVENT)&CPanelOptionsAudio::OnScrollVal);
            lSliders[nIndex] = pSlider;
        }
    }
    m_lbLabels.AddControls(lLabels, TRUE, FALSE, FALSE, TRUE);
    m_lbSliders.AddControls(lSliders, TRUE, FALSE, FALSE, TRUE);
    m_lbLabels.SetSelectedControl(0, FALSE);
}

// PC 0x0056F6B0
void CPanelOptionsVideo::OnExitNoSave(CGuiControl* pControl, long nParam)
{
    AurSetGamma(g_pAppBase->m_pGameOptions->m_fGamma);
    g_pAppBase->m_pGuiManager->DeletePanel(PANEL_OPTIONS_VIDEO);
    g_pAppBase->m_pGuiManager->DeletePanel(PANEL_CONFIRMATION);
    if (!g_pAppBase->m_pGuiManager->m_bGameSceneSaved)
    {
        g_pAppBase->m_pGuiManager->NewPanel(PANEL_CUSTOM_VIDEO, 0);
    }
}

// PC 0x0056F8C0
void CPanelOptionsVideo::OnLeft(CGuiControl* pControl, long nParam)
{
    if (pControl->AsLabelHilight() != NULL || pControl->AsSlider() != NULL ||
        pControl == &m_lblArrowLeft || pControl == &m_lbLabels)
    {
        if (nParam == 1 || nParam == 3 || nParam == -1 || nParam == -3)
        {
            AdjustSlider(-1, &m_sldBright);
        }
    }
}

// PC 0x0056F920
void CPanelOptionsVideo::OnRight(CGuiControl* pControl, long nParam)
{
    if (pControl->AsLabelHilight() != NULL || pControl->AsSlider() != NULL ||
        pControl == &m_lblArrowRight || pControl == &m_lbLabels)
    {
        if (nParam == 1 || nParam == 3 || nParam == -1 || nParam == -3)
        {
            AdjustSlider(1, &m_sldBright);
        }
    }
}

// PC 0x0056F980
void CPanelOptionsVideo::OnDown(CGuiControl* pControl, long nParam)
{
    if (pControl->AsLabelHilight() != NULL || pControl->AsSlider() != NULL ||
        pControl == &m_lbLabels)
    {
        if (nParam == 1 || nParam == -1)
        {
            m_lbLabels.ClearAutoScroll();
            SetActiveControl(&m_btnAccept, FALSE);
        }
    }
}

// PC 0x0056F9E0
void CPanelOptionsDifficulty::OnExitNoSave(CGuiControl* pControl, long nParam)
{
    g_pAppBase->m_pGuiManager->DeletePanel(PANEL_OPTIONS_DIFFICULTY);
    g_pAppBase->m_pGuiManager->DeletePanel(PANEL_CONFIRMATION);
    if (!g_pAppBase->m_pGuiManager->m_bGameSceneSaved)
    {
        g_pAppBase->m_pGuiManager->NewPanel(PANEL_OPTIONS, 0);
    }
    CGuiPanel* pHelpBar = m_pManager->AsWarriorsManager()->GetPanel(PANEL_HELP_BAR);
    pHelpBar->m_cEventScheduler.AddEventFade(1.0f, 0.0f, 0.05f, 0.5f, 0.0f, GUI_EVENT_TYPE_APPEND);
}

// PC 0x0056FA60
void CPanelOptionsDifficulty::ShowMessage(unsigned int nStrRef)
{
    m_pManager->AsWarriorsManager()->NewPanel(PANEL_CONFIRMATION, 0);
    CPanelConfirmation* pConfirm = (CPanelConfirmation*)m_pManager->AsWarriorsManager()->GetPanel(PANEL_CONFIRMATION);
    pConfirm->HideCancelButton(TRUE);
    pConfirm->SetTextLabel(nStrRef);
}

// PC 0x0056FB70
void CPanelOptionsFeedback::OnExitNoSave(CGuiControl* pControl, long nParam)
{
    g_pAppBase->m_pGuiManager->DeletePanel(PANEL_OPTIONS_FEEDBACK);
    g_pAppBase->m_pGuiManager->DeletePanel(PANEL_CONFIRMATION);
    if (!g_pAppBase->m_pGuiManager->m_bGameSceneSaved)
    {
        g_pAppBase->m_pGuiManager->NewPanel(PANEL_OPTIONS, 0);
    }
    CGuiPanel* pHelpBar = m_pManager->AsWarriorsManager()->GetPanel(PANEL_HELP_BAR);
    pHelpBar->m_cEventScheduler.AddEventFade(1.0f, 0.0f, 0.05f, 0.5f, 0.0f, GUI_EVENT_TYPE_APPEND);
}

// PC 0x00570050
void CPanelOptionsControl::OnOkButton(CGuiControl* pControl, long nParam)
{
    if (nParam == 1 || nParam == (long)&CGuiManager::m_MouseInfo)
    {
        OnSaveAndExit(pControl, nParam);
    }
}

// PC 0x005705F0
void CPanelOptionsControl::OnKBMSScreen(CGuiControl* pControl, long nParam)
{
    if (nParam == 1 || nParam == (long)&CGuiManager::m_MouseInfo)
    {
        m_pManager->AsWarriorsManager()->NewPanel(PANEL_CONTROL_DISPLAY, 0);
    }
}

// PC 0x00570620
void CPanelOptionsControl::OnContScreen(CGuiControl* pControl, long nParam)
{
    if (nParam == 1 || nParam == (long)&CGuiManager::m_MouseInfo)
    {
        m_pManager->AsWarriorsManager()->NewPanel(PANEL_CONTROLLER_DISPLAY, 0);
    }
}

// PC 0x00571340
void CPanelOptionsVideo::OnDefault(CGuiControl* pControl, long nParam)
{
    m_sldBright.SetCurValue((int)(m_sldBright.m_nMaxValue * 0.5f));
    AurSetGamma(1.0f);
}

// PC 0x00571FB0
void CPanelOptionsDifficulty::OnMouseWheel(CGuiControl* pControl, long nParam)
{
    if (((CGuiMouseInfo*)nParam)->m_nWheel > 0)
    {
        OnRight(pControl, 1);
    }
    else
    {
        OnLeft(pControl, -1);
    }
}

// PC 0x005730B0
void CPanelOptionsControl::OnBackButton(CGuiControl* pControl, long nParam)
{
    if (nParam == 1 || nParam == (long)&CGuiManager::m_MouseInfo)
    {
        m_pManager->AsWarriorsManager()->PlayGuiSound(1);
        ConfirmSaveChanges();
    }
}

// PC 0x00573730
void CPanelOptionsVideo::Draw(float fElapsed)
{
    CGuiPanel::Draw(fElapsed);
    CheckScreenScroll();
}

// PC 0x00573750
void CPanelOptionsVideo::OnBackButton(CGuiControl* pControl, long nParam)
{
    if (nParam == 1 || nParam == (long)&CGuiManager::m_MouseInfo)
    {
        g_pAppBase->m_pGuiManager->PlayGuiSound(1);
        ConfirmSaveChanges();
    }
}

// PC 0x00573780
void CPanelOptionsVideo::OnSaveAndExit(CGuiControl* pControl, long nParam)
{
    WriteOptions();
    g_pAppBase->m_pGuiManager->DeletePanel(PANEL_OPTIONS_VIDEO);
    g_pAppBase->m_pGuiManager->DeletePanel(PANEL_CONFIRMATION);
    if (!g_pAppBase->m_pGuiManager->m_bGameSceneSaved)
    {
        g_pAppBase->m_pGuiManager->NewPanel(PANEL_CUSTOM_VIDEO, 0);
    }
}

// PC 0x005737E0
void CPanelOptionsDifficulty::OnBackButton(CGuiControl* pControl, long nParam)
{
    if (nParam == 1 || nParam == (long)&CGuiManager::m_MouseInfo)
    {
        g_pAppBase->m_pGuiManager->PlayGuiSound(1);
        ConfirmSaveChanges();
    }
}

// PC 0x00573810
void CPanelOptionsDifficulty::OnSaveAndExit(CGuiControl* pControl, long nParam)
{
    WriteOptions();
    g_pAppBase->m_pGuiManager->DeletePanel(PANEL_OPTIONS_DIFFICULTY);
    g_pAppBase->m_pGuiManager->DeletePanel(PANEL_CONFIRMATION);
    if (!g_pAppBase->m_pGuiManager->m_bGameSceneSaved)
    {
        g_pAppBase->m_pGuiManager->NewPanel(PANEL_OPTIONS, 0);
    }
    CGuiPanel* pHelpBar = m_pManager->AsWarriorsManager()->GetPanel(PANEL_HELP_BAR);
    pHelpBar->m_cEventScheduler.AddEventFade(1.0f, 0.0f, 0.05f, 0.5f, 0.0f, GUI_EVENT_TYPE_APPEND);
}

// PC 0x00573960
void CPanelOptionsFeedback::OnBackButton(CGuiControl* pControl, long nParam)
{
    if (nParam == 1 || nParam == (long)&CGuiManager::m_MouseInfo)
    {
        g_pAppBase->m_pGuiManager->PlayGuiSound(1);
        ConfirmSaveChanges();
    }
}

// PC 0x00573990
void CPanelOptionsFeedback::OnSaveAndExit(CGuiControl* pControl, long nParam)
{
    WriteOptions();
    g_pAppBase->m_pGuiManager->DeletePanel(PANEL_OPTIONS_FEEDBACK);
    g_pAppBase->m_pGuiManager->DeletePanel(PANEL_CONFIRMATION);
    if (!g_pAppBase->m_pGuiManager->m_bGameSceneSaved)
    {
        g_pAppBase->m_pGuiManager->NewPanel(PANEL_OPTIONS, 0);
    }
    CGuiPanel* pHelpBar = m_pManager->AsWarriorsManager()->GetPanel(PANEL_HELP_BAR);
    pHelpBar->m_cEventScheduler.AddEventFade(1.0f, 0.0f, 0.05f, 0.5f, 0.0f, GUI_EVENT_TYPE_APPEND);
}

// PC 0x00575620
void CPanelOptionsFeedback::OnSelectButton(CGuiControl* pControl, long nParam)
{
    CGuiControl* pSelected = m_lbLabels.GetSelectedControl();
    if (nParam == 1 || nParam == (long)&CGuiManager::m_MouseInfo)
    {
        OnSaveAndExit(pSelected, nParam);
    }
}

const unsigned int CPanelOptionsVideo::aButtonStrRefLabels[NUM_VIDEO_OPTIONS] =
{
    0xA6
};

const unsigned int CPanelOptionsVideo::aButtonStrRefDescriptions[NUM_VIDEO_OPTIONS] =
{
    0xA7
};

// PC 0x0056F720
void CPanelOptionsVideo::OnControlSelect(CGuiControl* pControl, long nParam)
{
    if (pControl->AsLabelHilight() != NULL)
    {
        m_lblDescription.m_cText.m_cParams.SetStrRef(aButtonStrRefDescriptions[m_lbLabels.m_nSelectedItem]);
        SetActiveControl(&m_lbLabels, FALSE);
        return;
    }
    if (pControl == &m_btnAccept)
    {
        m_lblDescription.m_cText.m_cParams.SetStrRef(0x1FC42);
        m_lbLabels.SetSelectedControl(-1, FALSE);
        return;
    }
    if (pControl == &m_btnCancel)
    {
        m_lblDescription.m_cText.m_cParams.SetStrRef(0x1FC2F);
        m_lbLabels.SetSelectedControl(-1, FALSE);
        return;
    }
    if (pControl == &m_btnDefault)
    {
        m_lblDescription.m_cText.m_cParams.SetStrRef(0x1FC43);
        m_lbLabels.SetSelectedControl(-1, FALSE);
        return;
    }
    if (pControl->AsSlider() != NULL || pControl == &m_lblArrowLeft || pControl == &m_lblArrowRight)
    {
        m_lblDescription.m_cText.m_cParams.SetStrRef(aButtonStrRefDescriptions[0]);
        m_lbLabels.SetSelectedControl(0, FALSE);
        SetActiveControl(&m_lbLabels, FALSE);
    }
}

// PC 0x0056FAA0
void CPanelOptionsFeedback::ModSubtitleText(int nAmount)
{
    int nSubtitle = (m_lblSubtitle.m_nUserData + nAmount) % 4;
    while (nSubtitle < 0)
    {
        nSubtitle += 4;
    }
    unsigned int nText = 0;
    unsigned int nDescription = 0;
    switch (nSubtitle)
    {
        case 0:
            nText = 0x12ED9;
            nDescription = 0x1F884;
            break;
        case 1:
            nText = 0x1F881;
            nDescription = 0x1F885;
            break;
        case 2:
            nText = 0x1F882;
            nDescription = 0x1F886;
            break;
        case 3:
            nText = 0x1F883;
            nDescription = 0x1F887;
            break;
    }
    m_lblSubtitle.m_cText.m_cParams.SetStrRef(nText);
    m_lblSubtitle.m_nUserData = nSubtitle;
    CGuiControl* pSelected = m_lbLabels.GetSelectedControl();
    if (pSelected != NULL)
    {
        CGuiLabelHilight* pLabel = pSelected->AsLabelHilight();
        if (pLabel != NULL && pLabel->m_cText.m_cParams.m_nStrRef == 0xAB)
        {
            m_lblDescription.m_cText.m_cParams.SetStrRef(nDescription);
        }
    }
}

// PC 0x0056FBF0
void CPanelOptionsFeedback::OnLeft(CGuiControl* pControl, long nParam)
{
    if (nParam == -1 || nParam == (long)&CGuiManager::m_MouseInfo)
    {
        CGuiControl* pTarget;
        if (m_pActiveControl == &m_lbLabels)
        {
            pTarget = m_lbLabels.GetSelectedControl();
        }
        else
        {
            pTarget = pControl;
        }
        if (pTarget->AsLabelHilight() != NULL)
        {
            unsigned int nStrRef = pTarget->AsLabelHilight()->m_cText.m_cParams.m_nStrRef;
            if (nStrRef == 0xAB)
            {
                ModSubtitleText(3);
            }
            else if (nStrRef != 0xA9)
            {
                CGuiButtonToggle* pToggle = (CGuiButtonToggle*)m_lbToggle.GetControl(m_lbLabels.m_nSelectedItem);
                if (pToggle != NULL)
                {
                    pToggle->m_bToggled = !pToggle->m_bToggled;
                    pToggle->m_cText.m_cParams.SetStrRef(pToggle->m_bToggled ? STRREF_OPTION_ON : STRREF_OPTION_OFF);
                }
            }
        }
    }
}

// PC 0x0056FCA0
void CPanelOptionsFeedback::OnRight(CGuiControl* pControl, long nParam)
{
    CGuiControl* pTarget;
    if (nParam == 1 || nParam == (long)&CGuiManager::m_MouseInfo)
    {
        if (m_pActiveControl == &m_lbLabels)
        {
            pTarget = m_lbLabels.GetSelectedControl();
        }
        else
        {
            pTarget = pControl;
        }
        if (pTarget->AsLabelHilight() != NULL)
        {
            unsigned int nStrRef = pTarget->AsLabelHilight()->m_cText.m_cParams.m_nStrRef;
            if (nStrRef == 0xAB)
            {
                ModSubtitleText(1);
            }
            else if (nStrRef != 0xA9)
            {
                CGuiButtonToggle* pToggle = (CGuiButtonToggle*)m_lbToggle.GetControl(m_lbLabels.m_nSelectedItem);
                if (pToggle != NULL)
                {
                    pToggle->m_bToggled = !pToggle->m_bToggled;
                    pToggle->m_cText.m_cParams.SetStrRef(pToggle->m_bToggled ? STRREF_OPTION_ON : STRREF_OPTION_OFF);
                }
            }
        }
    }
}

// PC 0x0056FEB0
void CPanelOptionsControl::OnExitNoSave(CGuiControl* pControl, long nParam)
{
    m_pManager->AsWarriorsManager()->PlayGuiSound(1);
    CGuiPanel* pHelpBar = m_pManager->AsWarriorsManager()->GetPanel(PANEL_HELP_BAR);
    pHelpBar->m_cEventScheduler.AddEventFade(1.0f, 0.0f, 0.05f, 0.5f, 0.0f, GUI_EVENT_TYPE_APPEND);
    g_pAppBase->m_pGuiManager->DeletePanel(PANEL_OPTIONS_CONTROL);
    g_pAppBase->m_pGuiManager->DeletePanel(PANEL_CONFIRMATION);
    if (!g_pAppBase->m_pGuiManager->m_bGameSceneSaved)
    {
        g_pAppBase->m_pGuiManager->NewPanel(PANEL_OPTIONS, 0);
    }
}

// PC 0x005724D0
void CPanelOptionsDifficulty::OnListUp(CGuiControl* pControl, long nParam)
{
    CGuiListBox* pList = pControl->AsListBox();
    if (pList == NULL)
    {
        pList = pControl->m_pParent->AsCGuiListBox();
    }
    if (nParam == 1 || nParam == 3)
    {
        m_bPassInputToControl = FALSE;
        if (pList == NULL)
        {
            if (nParam == 1)
            {
                m_lbLabels.SetSelectedControl(m_lbLabels.GetNumItems() - 1, FALSE);
                SetActiveControl(&m_lbLabels, FALSE);
            }
        }
        else if (m_lbLabels.m_nSelectedItem == 0)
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

// PC 0x00572560
void CPanelOptionsDifficulty::OnListDown(CGuiControl* pControl, long nParam)
{
    CGuiListBox* pList = pControl->AsListBox();
    if (pList == NULL)
    {
        pList = pControl->m_pParent->AsCGuiListBox();
    }
    if (nParam == -1 || nParam == -3)
    {
        m_bPassInputToControl = FALSE;
        if (pList == NULL)
        {
            if (nParam == -1)
            {
                m_lbLabels.SetSelectedControl(0, FALSE);
                SetActiveControl(&m_lbLabels, FALSE);
            }
        }
        else if (m_lbLabels.m_nSelectedItem == m_lbLabels.GetNumItems() - 1)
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

// PC 0x005728F0
void CPanelOptionsFeedback::OnListUp(CGuiControl* pControl, long nParam)
{
    if (nParam == 1 || nParam == 3)
    {
        m_bPassInputToControl = FALSE;
        if (m_pActiveControl == &m_lbLabels)
        {
            if (m_lbLabels.m_nSelectedItem == 0)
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
        else if (nParam == 1)
        {
            m_lbLabels.SetSelectedControl(m_lbLabels.GetNumItems() - 1, FALSE);
            SetActiveControl(&m_lbLabels, FALSE);
        }
    }
}

// PC 0x00572970
void CPanelOptionsFeedback::OnListDown(CGuiControl* pControl, long nParam)
{
    if (nParam == -1 || nParam == -3)
    {
        m_bPassInputToControl = FALSE;
        if (m_pActiveControl == &m_lbLabels)
        {
            if (m_lbLabels.m_nSelectedItem == m_lbLabels.GetNumItems() - 1)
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
        else if (nParam == -1)
        {
            m_lbLabels.SetSelectedControl(0, FALSE);
            SetActiveControl(&m_lbLabels, FALSE);
        }
    }
}

// PC 0x005730E0
void CPanelOptionsControl::OnUp(CGuiControl* pControl, long nParam)
{
    if (nParam == 1 || nParam == 3)
    {
        if (m_pActiveControl != NULL && m_pActiveControl->AsCGuiListBox() != NULL)
        {
            m_bPassInputToControl = FALSE;
            if (m_lbLabels.m_nSelectedItem == 0)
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
        else if (nParam == 1 && m_pActiveControl == &m_btnCont)
        {
            m_lbLabels.SetSelectedControl(m_lbLabels.GetNumItems() - 1, TRUE);
            SetActiveControl(&m_lbLabels, FALSE);
        }
    }
}

// PC 0x00573170
void CPanelOptionsControl::OnDown(CGuiControl* pControl, long nParam)
{
    if (nParam == -1 || nParam == -3)
    {
        if (m_pActiveControl != NULL && m_pActiveControl->AsCGuiListBox() != NULL)
        {
            m_bPassInputToControl = FALSE;
            if (m_lbLabels.m_nSelectedItem == m_lbLabels.GetNumItems() - 1)
            {
                if (nParam == -1)
                {
                    SetActiveControl(&m_btnCont, FALSE);
                }
            }
            else
            {
                m_bPassInputToControl = TRUE;
            }
        }
        else if (nParam == -1 && m_pActiveControl != &m_btnCont && m_pActiveControl != &m_btnKBMS)
        {
            m_lbLabels.SetSelectedControl(0, TRUE);
            SetActiveControl(&m_lbLabels, FALSE);
        }
    }
}

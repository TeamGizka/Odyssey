#include <windows.h>
#include "exobase.h"
#include "aurora.h"
#include "aurinternal.h"
#include "twodimarray.h"
#include "exosoundinternal.h"
#include "nwsarea.h"
#include "appmanager.h"
#include "clientexoapp.h"
#include "clientexoappinternal.h"
#include "clientoptions.h"
#include "exobase.h"
#include "guiingame.h"
#include "swguioptions.h"
#include "swguiingame.h"

#include "swguiingamegameplay.h"
#include "swguiingameautopause.h"

#ifndef _XBOX
// Dead code: not in the PC executable
void CSWGuiOptionsGraphics::OnExitSlider(CSWGuiControl* pControl)
{
    CSWGuiImageParams* pParams = &pControl->AsSlider()->m_cImage.m_cParams;
    pParams->m_bPulsing = 0;
}
#endif
// Dead code: not in the PC executable
void CSWGuiOptionsMouse::OnExitSlider(CSWGuiControl* pControl)
{
    CSWGuiImageParams* pParams = &pControl->AsSlider()->m_cImage.m_cParams;
    pParams->m_bPulsing = 0;
}

#ifndef _XBOX
BOOL CSWGuiOptionsGraphicsAdvanced::OnFrameBuffer(CSWGuiControl* pControl)  // PC 0x006DDB10  Xbox 0x00014BBB
{
    int bFrameBuffer = (m_bFrameBuffer == FALSE);
    m_bChanged = TRUE;
    m_bFrameBuffer = bFrameBuffer;
    return bFrameBuffer;
}
// PC 0x006DDB30
void CSWGuiOptionsGraphicsAdvanced::OnSoftShadows(CSWGuiControl* pControl)
{
    if (pControl->m_bSelected != 0)
    {
        BOOL bSoftShadows = m_bSoftShadows;
        m_bChanged = TRUE;
        m_bSoftShadows = (bSoftShadows == FALSE);
    }
}
// PC 0x006DDB60
BOOL CSWGuiOptionsGraphicsAdvanced::OnVSync(CSWGuiControl* pControl)
{
    int bVSync = (m_bVSync == 0);
    m_bVSync = bVSync;
    return bVSync;
}
// PC 0x006DDB80
void CSWGuiOptionsGraphicsAdvanced::OnDiscardChanges(CSWGuiControl* pControl)
{
    m_bDiscard = TRUE;
    OnBButtonPressed(pControl);
}
#endif
// PC 0x006DDB90  Xbox 0x00118030
void CSWGuiOptionsSound::HandleInputEvent(int nEvent, int nState)
{
    if (nState != 0)
    {
        switch (nEvent)
        {
        case 45:
            m_pManager->PlayGuiSound(CSWGuiManager::GUISOUND_CLICK);
            break;
        case 40:
        case 46:
            m_pManager->PlayGuiSound(CSWGuiManager::GUISOUND_CLICK);
            m_pManager->PopModalPanel();
            m_bDeferredRemoval = 0;
            m_nExitState = EXITSTATE_DELETE;
            break;
#ifndef _XBOX
        case 57:
            m_lbDescription.HandleInputEvent(GUIEVENT_UP, 1);
            break;
        case 58:
            m_lbDescription.HandleInputEvent(GUIEVENT_DOWN, 1);
            break;
#endif
        }
    }
    return CSWGuiPanel::HandleInputEvent(nEvent, nState);
}
// PC 0x006DDC80  Xbox 0x00118320
void CSWGuiOptionsSound::SetDescription(unsigned long nStrRef)
{
#ifdef _XBOX
    CSWGuiTextParams* pParams = &m_lblDescription.m_cText.m_cParams;
    pParams->SetStrRef(nStrRef);
    CExoString sText(pParams->m_sText);
    CSWGuiListBox* pListBox = &m_lbDescription;
    pListBox->ClearItems();
    CSWGuiExtent cExtent = m_lblDescription.m_cExtent;
    if (sText.GetLength() > 0)
    {
        cExtent.m_nHeight = m_lblDescription.m_cText.GetIdealHeight();
    }
    else
    {
        cExtent.m_nHeight = m_lblDescription.m_cText.GetFontHeight();
    }
    m_lblDescription.SetExtent(cExtent);
    CSWGuiControl* pControl = &m_lblDescription;
    pListBox->AddControls(&pControl, 1, 0, 0, 0);
    pListBox->SetSelectedControl(&m_lblDescription, FALSE);
    BOOL bShowScrollIcon = pListBox->m_nContentHeight + pListBox->m_nPadding >
                              pListBox->m_cItemExtent.m_nHeight &&
                          pListBox->m_lItems.num > 0 &&
                          pListBox->m_bHideScrollIcon == 0;
    m_lblRAnalog.SetVisible(bShowScrollIcon);
#else
    m_lblDescription.m_cText.m_cParams.SetStrRef(nStrRef);
    CExoString sText(m_lblDescription.m_cText.m_cParams.m_sText);
    m_lbDescription.ClearItems();
    CSWGuiExtent cExtent = m_lblDescription.m_cExtent;
    if (sText.GetLength() > 0)
    {
        cExtent.m_nHeight = m_lblDescription.m_cText.GetIdealHeight();
    }
    else
    {
        cExtent.m_nHeight = m_lblDescription.m_cText.GetFontHeight();
    }
    m_lblDescription.SetExtent(cExtent);
    CSWGuiControl* pControl = &m_lblDescription;
    m_lbDescription.AddControls(&pControl, 1, 0, 0, 0);
    m_lbDescription.SetSelectedControl(&m_lblDescription, FALSE);
#endif
}
// PC 0x006DDD70
void CSWGuiOptionsSoundAdvanced::SetEAXText()
{
    CExoString sText;
    switch (m_nEAXMode)
    {
    case 0:
        m_btnEAX.m_cText.m_cParams.SetStrRef(48573);
        break;
    case 2:
        m_btnEAX.m_cText.m_cParams.SetStrRef(48575);
        break;
    case 3:
        m_btnEAX.m_cText.m_cParams.SetStrRef(48576);
        break;
    default:
        m_btnEAX.m_cText.m_cParams.SetStrRef(48574);
        break;
    }
    CSWGuiButton* pLeft = &m_btnEAXLeft;
    pLeft->SetVisible(TRUE);
    CSWGuiButton* pRight = &m_btnEAXRight;
    pRight->SetVisible(TRUE);
    int nBest;
#ifdef _XBOX
    nBest = 3;
#else
    if (g_pExoSound->GetBestEAXAvailable() > 3)
    {
        nBest = 3;
    }
    else
    {
        nBest = g_pExoSound->GetBestEAXAvailable();
    }
#endif
    if (m_nEAXMode == 0)
    {
        pLeft->SetVisible(FALSE);
    }
    else if (m_nEAXMode == nBest)
    {
        pRight->SetVisible(FALSE);
    }
}
// PC 0x006DDE50
void CSWGuiOptionsSoundAdvanced::SetDescription(unsigned long nStrRef)
{
    m_lblDescription.m_cText.m_cParams.SetStrRef(nStrRef);
    CExoString sText(m_lblDescription.m_cText.m_cParams.m_sText);
    m_lbDescription.ClearItems();
    CSWGuiExtent cExtent = m_lblDescription.m_cExtent;
    if (sText.GetLength() > 0)
    {
        cExtent.m_nHeight = m_lblDescription.m_cText.GetIdealHeight();
    }
    else
    {
        cExtent.m_nHeight = m_lblDescription.m_cText.GetFontHeight();
    }
    m_lblDescription.SetExtent(cExtent);
    CSWGuiControl* pControl = &m_lblDescription;
    m_lbDescription.AddControls(&pControl, 1, 0, 0, 0);
    m_lbDescription.SetSelectedControl(&m_lblDescription, FALSE);
}
// PC 0x006DDF40
void CSWGuiOptionsSoundAdvanced::EnableEAXControls(BOOL bEnable)
{
    m_btnEAX.SetEnabled(bEnable);
    Vector* pColor = &CGuiInGame::COLOR_BLUE;
    if (!bEnable)
    {
        pColor = &CGuiInGame::DISABLED_TEXT;
    }
    m_btnEAX.m_cText.m_cParams.SetColor(*pColor);
    m_btnEAXRight.SetEnabled(bEnable);
    m_btnEAXLeft.SetEnabled(bEnable);
}
// PC 0x006DDFA0
void CSWGuiOptionsSoundAdvanced::OnEnterOption(CSWGuiControl* pControl)
{
    if (pControl == &m_cbForceSoftware)
    {
        SetDescription(48577);
        return;
    }
    if (pControl == &m_btnEAX || pControl == &m_btnEAXRight ||
        pControl == &m_btnEAXLeft)
    {
        SetDescription(48578);
    }
}
// PC 0x006DDFF0
void CSWGuiOptionsSoundAdvanced::OnDiscardChanges(CSWGuiControl* pControl)
{
    m_bDiscard = TRUE;
    OnBButtonPressed(pControl);
}
// PC 0x006DE000  Xbox 0x00118460
void CSWGuiOptionsCheckbox::SetExtent(const CSWGuiExtent& cExtent)
{
    CSWGuiExtent cBox;
    cBox.m_nLeft = cExtent.m_nLeft;
    cBox.m_nTop = cExtent.m_nTop;
    cBox.m_nWidth = 25;
    cBox.m_nHeight = 25;
    cBox.m_nTop += (cExtent.m_nHeight - cBox.m_nHeight) / 2 + 2;
    m_cBorder.SetExtent(cBox);
    m_cHilite.SetExtent(cBox);
    m_cToggleHilite.SetExtent(cBox);
    m_cToggleBorder.SetExtent(cBox);
    CSWGuiExtent cText = cExtent;
    cText.m_nLeft += 30;
    cText.m_nWidth -= 30;
    m_cText.SetExtent(cText);
    m_cExtent = cExtent;
}
// PC 0x006DE0E0  Xbox 0x00118540
void CSWGuiOptionsCheckbox::Draw(float fElapsed)
{
    CSWGuiTextParams* pParams;
    if (m_bActive)
    {
        pParams = &m_cText.m_cParams;
        pParams->SetColor(CGuiInGame::COLOR_YELLOW);
        pParams->m_bPulsing = 1;
    }
#ifndef _XBOX
    else if (!m_bEnabled)
    {
        m_cText.m_cParams.SetColor(CGuiInGame::DISABLED_TEXT);
    }
#endif
    else
    {
        pParams = &m_cText.m_cParams;
        pParams->SetColor(CGuiInGame::COLOR_BLUE);
        pParams->m_bPulsing = 0;
    }
    CSWGuiButtonToggle::Draw(fElapsed);
}
// PC 0x006DE160  Xbox 0x00118590
void CSWGuiOptionsCheckbox::Load(CResGFF* pGFF, CResStruct& cStruct)
{
    CSWGuiButtonToggle::Load(pGFF, cStruct);
    m_cBorder.m_cParams.m_vColor = CGuiInGame::COLOR_BLUE;
    m_cToggleBorder.m_cParams.m_vColor = CGuiInGame::COLOR_BLUE;
    m_cHilite.m_cParams.m_vColor = CGuiInGame::COLOR_YELLOW;
    m_cToggleHilite.m_cParams.m_vColor = CGuiInGame::COLOR_YELLOW;
}
// PC 0x006DF390
void CSWGuiOptionsMouse::SetDescription(unsigned long nStrRef)
{
    m_lblDescription.m_cText.m_cParams.SetStrRef(nStrRef);
    CExoString sText(m_lblDescription.m_cText.m_cParams.m_sText);
    m_lbDescription.ClearItems();
    CSWGuiExtent cExtent = m_lblDescription.m_cExtent;
    if (sText.GetLength() > 0)
    {
        cExtent.m_nHeight = m_lblDescription.m_cText.GetIdealHeight();
    }
    else
    {
        cExtent.m_nHeight = m_lblDescription.m_cText.GetFontHeight();
    }
    m_lblDescription.SetExtent(cExtent);
    CSWGuiControl* pControl = &m_lblDescription;
    m_lbDescription.AddControls(&pControl, 1, 0, 0, 0);
    m_lbDescription.SetSelectedControl(&m_lblDescription, FALSE);
}
// PC 0x006DE200
void CSWGuiOptionsMouse::OnEnterSlider(CSWGuiControl* pControl)
{
    if (pControl == &m_sldMouseSen)
    {
        SetDescription(48013);
    }
    CSWGuiImageParams* pParams = &pControl->AsSlider()->m_cImage.m_cParams;
    pParams->m_bPulsing = 1;
}
// PC 0x006DE240
void CSWGuiOptionsMain::OnGameplayOpt(CSWGuiControl* pControl)
{
    int bSelected = pControl->m_bSelected;
    if (bSelected != FALSE)
    {
        CSWGuiInGameGameplay* pPanel = new CSWGuiInGameGameplay(GetManager());
        m_pManager->AddPanel(pPanel, CSWGuiManager::PANEL_MODE_MODAL, TRUE);
    }
}
// PC 0x006DE2C0
void CSWGuiOptionsMain::OnAutopauseOpt(CSWGuiControl* pControl)
{
    int bSelected = pControl->m_bSelected;
    if (bSelected != FALSE)
    {
        CSWGuiInGameAutoPause* pPanel = new CSWGuiInGameAutoPause(GetManager());
        m_pManager->AddPanel(pPanel, CSWGuiManager::PANEL_MODE_MODAL, TRUE);
    }
}
// Dead code: not in the PC executable
void CSWGuiOptionsMain::ClosePanel()
{
    g_pAppManager->GetClientExoApp()->SaveOptions();
}
// PC 0x006DE340  Xbox 0x00117B70
void CSWGuiOptionsMain::SetDescription(unsigned long nStrRef)
{
#ifdef _XBOX
    CSWGuiTextParams* pParams = &m_lblDescription.m_cText.m_cParams;
    pParams->SetStrRef(nStrRef);
    CExoString sText(pParams->m_sText);
    CSWGuiListBox* pListBox = &m_lbDescription;
    pListBox->ClearItems();
    CSWGuiExtent cExtent = m_lblDescription.m_cExtent;
    if (sText.GetLength() > 0)
    {
        cExtent.m_nHeight = m_lblDescription.m_cText.GetIdealHeight();
    }
    else
    {
        cExtent.m_nHeight = m_lblDescription.m_cText.GetFontHeight();
    }
    m_lblDescription.SetExtent(cExtent);
    CSWGuiControl* pControl = &m_lblDescription;
    pListBox->AddControls(&pControl, 1, 0, 0, 0);
    pListBox->SetSelectedControl(&m_lblDescription, FALSE);
    BOOL bShowScrollIcon = pListBox->m_nContentHeight + pListBox->m_nPadding >
                              pListBox->m_cItemExtent.m_nHeight &&
                          pListBox->m_lItems.num > 0 &&
                          pListBox->m_bHideScrollIcon == 0;
    m_lblRAnalog.SetVisible(bShowScrollIcon);
#else
    m_lblDescription.m_cText.m_cParams.SetStrRef(nStrRef);
    CExoString sText(m_lblDescription.m_cText.m_cParams.m_sText);
    m_lbDescription.ClearItems();
    CSWGuiExtent cExtent = m_lblDescription.m_cExtent;
    if (sText.GetLength() > 0)
    {
        cExtent.m_nHeight = m_lblDescription.m_cText.GetIdealHeight();
    }
    else
    {
        cExtent.m_nHeight = m_lblDescription.m_cText.GetFontHeight();
    }
    m_lblDescription.SetExtent(cExtent);
    CSWGuiControl* pControl = &m_lblDescription;
    m_lbDescription.AddControls(&pControl, 1, 0, 0, 0);
    m_lbDescription.SetSelectedControl(&m_lblDescription, FALSE);
#endif
}
// PC 0x006DE430
void CSWGuiOptionsFeedback::HandleInputEvent(int nEvent, int nState)
{
    if (nState != 0)
    {
        switch (nEvent)
        {
        case 40:
        case 46:
            m_pManager->PlayGuiSound(CSWGuiManager::GUISOUND_CLICK);
            m_pManager->PopModalPanel();
            m_bDeferredRemoval = 0;
            m_nExitState = EXITSTATE_DELETE;
            break;
        case 45:
            if (m_pActiveControl != NULL &&
                m_pActiveControl->AsButtonToggle() != NULL)
            {
                m_pManager->PlayGuiSound(3);
                CSWGuiButtonToggle* pToggle =
                    m_pActiveControl->AsButtonToggle();
                m_pActiveControl->AsButtonToggle()->SetSelected(
                    !pToggle->m_bIsSelected);
            }
            break;
#ifndef _XBOX
        case 57:
            m_lbDescription.HandleInputEvent(GUIEVENT_UP, 1);
            break;
        case 58:
            m_lbDescription.HandleInputEvent(GUIEVENT_DOWN, 1);
            break;
#endif
        }
    }
    return CSWGuiPanel::HandleInputEvent(nEvent, nState);
}
// PC 0x006DE550  Xbox 0x00117CB0
void CSWGuiOptionsFeedback::OnHide(CSWGuiControl* pControl)
{
    if (pControl->m_bSelected != 0)
    {
        BOOL bHide = (g_pAppManager->GetClientExoApp()->GetClientOptions()
                         ->m_bHideUnequippable == 0);
        CClientOptions* pOptions =
            g_pAppManager->GetClientExoApp()->GetClientOptions();
        pOptions->m_bHideUnequippable = bHide;
    }
}
// PC 0x006DE5A0  Xbox 0x00117D00
void CSWGuiOptionsFeedback::OnTutorial(CSWGuiControl* pControl)
{
    if (pControl->m_bSelected != 0)
    {
        BOOL bTutorial = (g_pAppManager->GetClientExoApp()->GetClientOptions()
                             ->m_bTutorialPopups == 0);
        CClientOptions* pOptions =
            g_pAppManager->GetClientExoApp()->GetClientOptions();
        pOptions->m_bTutorialPopups = bTutorial;
    }
}
// PC 0x006DE5F0  Xbox 0x00117D50
void CSWGuiOptionsFeedback::OnSubtitles(CSWGuiControl* pControl)
{
    if (pControl->m_bSelected != 0)
    {
        BOOL bSubtitles =
            (g_pAppManager->GetClientExoApp()->GetClientOptions()->m_bSubtitles ==
             0);
        CClientOptions* pOptions =
            g_pAppManager->GetClientExoApp()->GetClientOptions();
        pOptions->m_bSubtitles = bSubtitles;
    }
}
// PC 0x006DE640  Xbox 0x00117DA0
void CSWGuiOptionsFeedback::OnMiniMap(CSWGuiControl* pControl)
{
    if (pControl->m_bSelected != 0)
    {
        BOOL bMiniMap =
            (g_pAppManager->GetClientExoApp()->GetClientOptions()->m_bMiniMap ==
             0);
        CClientOptions* pOptions =
            g_pAppManager->GetClientExoApp()->GetClientOptions();
        pOptions->m_bMiniMap = bMiniMap;
        g_pAppManager->GetClientExoApp()->GetInGameGui()->InitializeMap();
    }
}
// PC 0x006DE6A0  Xbox 0x00117E50
void CSWGuiOptionsFeedback::OnFloaty(CSWGuiControl* pControl)
{
    if (pControl->m_bSelected != 0)
    {
#ifdef _XBOX
        BOOL bFloaty = (g_pAppManager->GetClientExoApp()->GetClientOptions()
                           ->m_bShowFloaty == 0);
        CClientOptions* pOptions =
            g_pAppManager->GetClientExoApp()->GetClientOptions();
        pOptions->m_bShowFloaty = bFloaty;
#else
        BOOL bFloaty = (g_pAppManager->GetClientExoApp()->GetClientOptions()
                           ->m_bFloatingNumbers == 0);
        CClientOptions* pOptions =
            g_pAppManager->GetClientExoApp()->GetClientOptions();
        pOptions->m_bFloatingNumbers = bFloaty;
#endif
    }
}
// PC 0x006DE6F0  Xbox 0x00117EA0
void CSWGuiOptionsFeedback::OnSummary(CSWGuiControl* pControl)
{
    if (pControl->m_bSelected != 0)
    {
        BOOL bSummary = (g_pAppManager->GetClientExoApp()->GetClientOptions()
                            ->m_bStatusSummary == 0);
        CClientOptions* pOptions =
            g_pAppManager->GetClientExoApp()->GetClientOptions();
        pOptions->m_bStatusSummary = bSummary;
    }
}
// PC 0x006DE740
void CSWGuiOptionsFeedback::OnHideInGameGUI(CSWGuiControl* pControl)
{
    if (pControl->m_bSelected != 0)
    {
        CClientOptions* pOptions =
            g_pAppManager->GetClientExoApp()->GetClientOptions();
        if (pOptions != NULL)
        {
            pOptions->m_bHideInGameGUI = ~pOptions->m_bHideInGameGUI;
        }
    }
}
// PC 0x006DE780
void CSWGuiOptionsFeedback::OnUseSmallFont(CSWGuiControl* pControl)
{
    if (pControl->m_bSelected != 0)
    {
        CClientOptions* pOptions =
            g_pAppManager->GetClientExoApp()->GetClientOptions();
        if (pOptions != NULL)
        {
            pOptions->SetUseSmallFonts(pOptions->m_bUseSmallFonts == 0);
        }
    }
}
// PC 0x006DE7C0
void CSWGuiOptionsFeedback::SetUpOptions()
{
    CClientOptions* pOptions =
        g_pAppManager->GetClientExoApp()->GetClientOptions();
    if (pOptions != NULL)
    {
#ifdef _XBOX
        unsigned BOOL bHide = pOptions->m_bHideUnequippable;
        CSWGuiButtonToggle* pToggle0 = m_aCheckboxes[0].AsButtonToggle();
        pToggle0->m_bIsSelected = bHide;
        unsigned BOOL bTutorial = pOptions->m_bTutorialPopups;
        CSWGuiButtonToggle* pToggle1 = m_aCheckboxes[1].AsButtonToggle();
        pToggle1->m_bIsSelected = bTutorial;
        unsigned BOOL bSubtitles = pOptions->m_bSubtitles;
        CSWGuiButtonToggle* pToggle2 = m_aCheckboxes[2].AsButtonToggle();
        pToggle2->m_bIsSelected = bSubtitles;
        unsigned BOOL bMiniMap = pOptions->m_bMiniMap;
        CSWGuiButtonToggle* pToggle3 = m_aCheckboxes[3].AsButtonToggle();
        pToggle3->m_bIsSelected = bMiniMap;
        unsigned BOOL bFloaty = pOptions->m_bShowFloaty;
        CSWGuiButtonToggle* pToggle5 = m_aCheckboxes[5].AsButtonToggle();
        pToggle5->m_bIsSelected = bFloaty;
        unsigned BOOL bRumble = pOptions->m_bFloatingNumbers;
        CSWGuiButtonToggle* pToggle4 = m_aCheckboxes[4].AsButtonToggle();
        pToggle4->m_bIsSelected = bRumble;
        unsigned BOOL bSummary = pOptions->m_bStatusSummary;
        CSWGuiButtonToggle* pToggle6 = m_aCheckboxes[6].AsButtonToggle();
        pToggle6->m_bIsSelected = bSummary;
#else
        CSWGuiControl* pControl;
        CSWGuiButtonToggle* pToggle;
        BOOL bValue;
        pControl = m_lbOptions.GetControl(0);
        bValue = pOptions->m_bHideUnequippable;
        pToggle = pControl->AsButtonToggle();
        pToggle->m_bIsSelected = bValue;
        pControl = m_lbOptions.GetControl(1);
        bValue = (pOptions->m_bTutorialPopups != 0);
        pToggle = pControl->AsButtonToggle();
        pToggle->m_bIsSelected = bValue;
        pControl = m_lbOptions.GetControl(2);
        bValue = (pOptions->m_bSubtitles != 0);
        pToggle = pControl->AsButtonToggle();
        pToggle->m_bIsSelected = bValue;
        pControl = m_lbOptions.GetControl(3);
        bValue = (pOptions->m_bMiniMap != 0);
        pToggle = pControl->AsButtonToggle();
        pToggle->m_bIsSelected = bValue;
        pControl = m_lbOptions.GetControl(4);
        bValue = (pOptions->m_bFloatingNumbers != 0);
        pToggle = pControl->AsButtonToggle();
        pToggle->m_bIsSelected = bValue;
        pControl = m_lbOptions.GetControl(5);
        bValue = (pOptions->m_bStatusSummary != 0);
        pToggle = pControl->AsButtonToggle();
        pToggle->m_bIsSelected = bValue;
        pControl = m_lbOptions.GetControl(6);
        bValue = (pOptions->m_bHideInGameGUI != 0);
        pToggle = pControl->AsButtonToggle();
        pToggle->m_bIsSelected = bValue;
        pControl = m_lbOptions.GetControl(7);
        bValue = (pOptions->m_bUseSmallFonts != 0);
        pToggle = pControl->AsButtonToggle();
        pToggle->m_bIsSelected = bValue;
        pControl = m_lbOptions.GetControl(8);
        bValue = (pOptions->m_bEnableTooltips != 0);
        pToggle = pControl->AsButtonToggle();
        pToggle->m_bIsSelected = bValue;
#endif
    }
}
// PC 0x006DE9B0  Xbox 0x00117EF0
void CSWGuiOptionsFeedback::SetDescription(unsigned long nStrRef)
{
#ifdef _XBOX
    CSWGuiTextParams* pParams = &m_lblDescription.m_cText.m_cParams;
    pParams->SetStrRef(nStrRef);
    CExoString sText(pParams->m_sText);
    CSWGuiListBox* pListBox = &m_lbDescription;
    pListBox->ClearItems();
    CSWGuiExtent cExtent = m_lblDescription.m_cExtent;
    if (sText.GetLength() > 0)
    {
        cExtent.m_nHeight = m_lblDescription.m_cText.GetIdealHeight();
    }
    else
    {
        cExtent.m_nHeight = m_lblDescription.m_cText.GetFontHeight();
    }
    m_lblDescription.SetExtent(cExtent);
    CSWGuiControl* pControl = &m_lblDescription;
    pListBox->AddControls(&pControl, 1, 0, 0, 0);
    pListBox->SetSelectedControl(&m_lblDescription, FALSE);
    BOOL bShowScrollIcon = pListBox->m_nContentHeight + pListBox->m_nPadding >
                              pListBox->m_cItemExtent.m_nHeight &&
                          pListBox->m_lItems.num > 0 &&
                          pListBox->m_bHideScrollIcon == 0;
    m_lblRAnalog.SetVisible(bShowScrollIcon);
#else
    m_lblDescription.m_cText.m_cParams.SetStrRef(nStrRef);
    CExoString sText(m_lblDescription.m_cText.m_cParams.m_sText);
    m_lbDescription.ClearItems();
    CSWGuiExtent cExtent = m_lblDescription.m_cExtent;
    if (sText.GetLength() > 0)
    {
        cExtent.m_nHeight = m_lblDescription.m_cText.GetIdealHeight();
    }
    else
    {
        cExtent.m_nHeight = m_lblDescription.m_cText.GetFontHeight();
    }
    m_lblDescription.SetExtent(cExtent);
    CSWGuiControl* pControl = &m_lblDescription;
    m_lbDescription.AddControls(&pControl, 1, 0, 0, 0);
    m_lbDescription.SetSelectedControl(&m_lblDescription, FALSE);
#endif
}
// PC 0x006DEAA0
void CSWGuiOptionsFeedback::OnEnableToolTips(CSWGuiControl* pControl)
{
    if (pControl->m_bSelected != 0)
    {
        CClientOptions* pOptions =
            g_pAppManager->GetClientExoApp()->GetClientOptions();
        if (pOptions != NULL)
        {
            pOptions->m_bEnableTooltips = ~pOptions->m_bEnableTooltips;
        }
    }
}

#ifndef _XBOX
void CSWGuiOptionsGraphics::HandleInputEvent(int nEvent, int nState)  // PC 0x006DEAE0
{
    if (nState != 0)
    {
        switch (nEvent)
        {
        case 40:
        case 46:
            m_pManager->PlayGuiSound(CSWGuiManager::GUISOUND_CLICK);
            m_pManager->PopModalPanel();
            m_bDeferredRemoval = 0;
            m_nExitState = EXITSTATE_DELETE;
            if (m_bReInitPending)
            {
                CExoIni cIni;
                CExoString sValue;
                {
                    BOOL bRead = cIni.ReadIniEntry(
                        sValue, ".\\swkotor.ini", "Graphics Options",
                        "Disable Vertex Buffer Objects");
                    if (bRead && sValue.AsINT() == 1)
                    {
                        AurDisableVertexBufferObjects();
                    }
                }
                ReInitAurora(g_nScreenWidth, g_nScreenHeight, g_nBitsPerPixel,
                             g_pAurora->FullScreen(), TRUE);
                {
                    BOOL bRead = cIni.ReadIniEntry(sValue, ".\\swkotor.ini",
                                                  "Graphics Options",
                                                  "Disable Write-Only VBO");
                    if (bRead)
                    {
                        if (sValue.AsINT() == 1)
                        {
                            AurDisableVertexBufferObjectsWriteOnly();
                        }
                        else
                        {
                            AurEnableVertexBufferObjectsWriteOnly();
                        }
                    }
                }
                m_bReInitPending = FALSE;
            }
            break;
        case 45:
            m_pManager->PlayGuiSound(CSWGuiManager::GUISOUND_CLICK);
            break;
        }
    }
    return CSWGuiPanel::HandleInputEvent(nEvent, nState);
}
// PC 0x006DED30
void CSWGuiOptionsGraphics::OnMoveGammaSlider(CSWGuiControl* pControl)
{
    int nMax = pControl->AsSlider()->m_nMaxValue;
    int nValue = pControl->AsSlider()->m_nCurValue;
    float fGamma = 2.0f - (float)nValue / nMax * 1.77f;
    g_pAurora->ResetGammaRamp(fGamma, FALSE);
    g_pAppManager->GetClientExoApp()->GetClientOptions()->m_nBrightness = nValue;
}
#endif
// PC 0x006E6170
void CSWGuiOptionsMouse::OnPanelAdded()
{
    CSWGuiPanel::OnPanelAdded();
}
// PC 0x006DED90  Xbox 0x001181E0
void CSWGuiOptionsSound::OnExitSlider(CSWGuiControl* pControl)
{
    CSWGuiImageParams* pParams = &pControl->AsSlider()->m_cImage.m_cParams;
    pParams->m_bPulsing = 0;
}

#ifndef _XBOX
void CSWGuiOptionsGraphics::OnShadows(CSWGuiControl* pControl)  // PC 0x006DEDB0
{
    if (pControl->m_bSelected != 0)
    {
        CClientOptions* pOptions =
            g_pAppManager->GetClientExoApp()->GetClientOptions();
        if (pOptions != NULL)
        {
            pOptions->SetShadows(pOptions->m_nShadows == 0);
            if (pOptions->m_nShadows == 0)
            {
                pOptions->SetSoftShadows(0);
            }
        }
    }
}
// PC 0x006DEE00
void CSWGuiOptionsGraphics::OnGrass(CSWGuiControl* pControl)
{
    if (pControl->m_bSelected != 0)
    {
        CClientOptions* pOptions =
            g_pAppManager->GetClientExoApp()->GetClientOptions();
        CClientExoApp* pClient = g_pAppManager->GetClientExoApp();
        BOOL bGrass = pOptions->m_nGrass;
        pClient->GetClientOptions()->SetGrass(bGrass == FALSE);
    }
}
// PC 0x006DEE40
void CSWGuiOptionsGraphics::SetDescription(unsigned long nStrRef)
{
    m_lblDescription.m_cText.m_cParams.SetStrRef(nStrRef);
    CExoString sText(m_lblDescription.m_cText.m_cParams.m_sText);
    m_lbDescription.ClearItems();
    CSWGuiExtent cExtent = m_lblDescription.m_cExtent;
    if (sText.GetLength() > 0)
    {
        cExtent.m_nHeight = m_lblDescription.m_cText.GetIdealHeight();
    }
    else
    {
        cExtent.m_nHeight = m_lblDescription.m_cText.GetFontHeight();
    }
    m_lblDescription.SetExtent(cExtent);
    CSWGuiControl* pControl = &m_lblDescription;
    m_lbDescription.AddControls(&pControl, 1, 0, 0, 0);
    m_lbDescription.SetSelectedControl(&m_lblDescription, FALSE);
}
// PC 0x006DEF30
void CSWGuiOptionsGraphics::SetUpOptions()
{
    CClientOptions* pOptions =
        g_pAppManager->GetClientExoApp()->GetClientOptions();
    if (pOptions != NULL)
    {
        unsigned char nBrightness = pOptions->m_nBrightness;
        m_sldGamma.AsSlider()->SetCurValue(nBrightness);
        OnMoveGammaSlider(&m_sldGamma);
        if (pOptions->m_nSoftShadows != 0)
        {
            pOptions->SetShadows(1);
        }
        int nShadows = pOptions->m_nShadows;
        CSWGuiButtonToggle* pToggle = m_cbShadows.AsButtonToggle();
        pToggle->m_bIsSelected = nShadows;
        int nGrass = pOptions->m_nGrass;
        pToggle = m_cbGrass.AsButtonToggle();
        pToggle->m_bIsSelected = nGrass;
    }
}
// PC 0x006DEFE0
void CSWGuiOptionsGraphicsAdvanced::SetNewOptions()
{
    CClientOptions* pOptions =
        g_pAppManager->GetClientExoApp()->GetClientOptions();
    if (pOptions != NULL)
    {
        pOptions->SetAntiAlias(m_nAntiAlias);
        pOptions->SetTexQual(m_nTexQual);
        pOptions->SetFrameBuffer(m_bFrameBuffer);
        pOptions->SetAnisotropy(m_nAnisotropy);
        pOptions->SetVSync(m_bVSync);
        pOptions->SetSoftShadows(m_bSoftShadows);
        if (m_bSoftShadows)
        {
            pOptions->SetShadows(1);
        }
    }
}
// PC 0x006DF070
void CSWGuiOptionsGraphicsAdvanced::SetTexQualText()
{
    int nStrRef;
    C2DA* p2DA = new C2DA("texpacks", FALSE);
    if (p2DA != NULL)
    {
        if (!p2DA->Load2DArray())
        {
            delete p2DA;
            return;
        }
        if (p2DA->m_nNumRows > 0)
        {
            BOOL bSuccess =
                p2DA->GetINTEntry(m_nTexQual, "StrrefName", &nStrRef);
            if (bSuccess)
            {
                m_btnTexQual.m_cText.m_cParams.SetStrRef(nStrRef);
            }
        }
        CSWGuiButton* pLeft = &m_btnTexQualLeft;
        pLeft->SetVisible(TRUE);
        m_btnTexQualRight.SetVisible(TRUE);
        if (m_nTexQual == 0)
        {
            pLeft->SetVisible(FALSE);
        }
        else if (m_nTexQual == 2)
        {
            m_btnTexQualRight.SetVisible(FALSE);
        }
        m_bChanged = TRUE;
        p2DA->Unload2DArray();
        delete p2DA;
    }
}
// PC 0x006DF1C0
void CSWGuiOptionsGraphicsAdvanced::SetAntiAliasText()
{
    switch (m_nAntiAlias)
    {
    case 0:
        m_btnAntiAlias.m_cText.m_cParams.SetStrRef(47996);
        break;
    case 2:
        m_btnAntiAlias.m_cText.m_cParams.SetStrRef(47997);
        break;
    case 4:
        m_btnAntiAlias.m_cText.m_cParams.SetStrRef(47999);
        break;
    case 6:
        m_btnAntiAlias.m_cText.m_cParams.SetStrRef(49124);
        break;
    case 8:
        m_btnAntiAlias.m_cText.m_cParams.SetStrRef(49125);
        break;
    }
    CSWGuiButton* pLeft = &m_btnAntiAliasLeft;
    pLeft->SetVisible(TRUE);
    CSWGuiButton* pRight = &m_btnAntiAliasRight;
    pRight->SetVisible(TRUE);
    if (m_nAntiAlias == 0)
    {
        pLeft->SetVisible(FALSE);
    }
    int nMax = 0;
    if (AurQueryAntiAliasingMode(2) != 0)
    {
        nMax = 2;
    }
    if (AurQueryAntiAliasingMode(4) != 0)
    {
        nMax = 4;
    }
    if (AurQueryAntiAliasingMode(6) != 0)
    {
        nMax = 6;
    }
    if (AurQueryAntiAliasingMode(8) != 0)
    {
        nMax = 8;
    }
    if (m_nAntiAlias == 8 || m_nAntiAlias >= nMax)
    {
        pRight->SetVisible(FALSE);
    }
    m_bChanged = TRUE;
}

#ifndef _XBOX
CSWGuiOptionsResolution::CSWGuiOptionsResolution(CSWGuiManager* pManager)  // PC 0x006E0710
    : CSWGuiPanel(pManager)
{
    StartLoadFromLayout("optresolution");
    InitControl(m_lblResolution, "LBL_RESOLUTION", TRUE);
    InitControl(m_lbResolutions, "LB_RESOLUTIONS", TRUE);
    InitControl(m_btnOk, "BTN_OK", TRUE);
    InitControl(m_btnCancel, "BTN_CANCEL", TRUE);
    StopLoadFromLayout();
    CSWGuiButton* pOk = &m_btnOk;
    pOk->AddEvent(
        GUIEVENT_ACTIVATE, this, (CSWGuiHandler)&CSWGuiOptionsResolution::OnResolutionChosen);
    pOk->m_bFocusable = 0;
    CSWGuiButton* pCancel = &m_btnCancel;
    pCancel->AddEvent(GUIEVENT_ACTIVATE, this, (CSWGuiHandler)&CSWGuiPanel::OnBButtonPressed);
    pCancel->m_bFocusable = 0;
    CSWGuiListBox* pList = &m_lbResolutions;
    pList->SetSelectOnLeftClick(TRUE);
    SetActiveControl(pList, FALSE);
    CSWGuiButton* pSelected = NULL;
    unsigned long nMode = 0;
    CExoArrayList<CSWGuiControl*> lstControls;
    CExoString sText;
    DEVMODE cDevMode;
    memset(&cDevMode, 0, sizeof(cDevMode));
    cDevMode.dmSize = 156;
    CSWGuiControl* pProtoItem = m_lbResolutions.m_pProtoItem;
    if (pProtoItem != NULL)
    {
        CSWGuiButton* pProto = pProtoItem->AsButton();
        while (EnumDisplaySettings(0, nMode, &cDevMode))
        {
            if (cDevMode.dmDisplayFrequency ==
                    CAuroraInterface::VIDEO_REFRESH_DEFAULT ||
                cDevMode.dmDisplayFrequency ==
                    CAuroraInterface::VIDEO_REFRESH_DEFAULT_ALTERNATE)
            {
                if (cDevMode.dmBitsPerPel ==
                        CClientExoAppInternal::VIDEO_BITS_PER_PIXEL &&
                    g_pAppManager->GetClientExoApp()
                            ->IsValidResolution(
                                cDevMode.dmPelsWidth,
                                cDevMode.dmPelsHeight) != 0)
                {
                    CSWGuiButton* pButton = new CSWGuiButton;
                    pButton->Initialize(pProto->m_cExtent, pProto);
                    sText.Format("%d x %d", cDevMode.dmPelsWidth,
                                 cDevMode.dmPelsHeight);
                    pButton->m_cText.m_cParams.SetText(sText);
                    pButton->m_nIndex = nMode;
                    pButton->AddEvent(
                        GUIEVENT_ACTIVATE, this,
                        (CSWGuiHandler)&CSWGuiOptionsResolution::
                            OnResolutionChosen);
                    lstControls.Add(pButton);
                    if (cDevMode.dmPelsWidth == g_nScreenWidth &&
                        cDevMode.dmPelsHeight == g_nScreenHeight)
                    {
                        pSelected = pButton;
                    }
                }
            }
            else
            {
                if (cDevMode.dmBitsPerPel ==
                        CClientExoAppInternal::VIDEO_BITS_PER_PIXEL &&
                    cDevMode.dmDisplayFrequency >=
                        CClientExoAppInternal::VIDEO_REFRESH_RATE &&
                    g_pAppManager->GetClientExoApp()
                            ->IsValidResolution(
                                cDevMode.dmPelsWidth,
                                cDevMode.dmPelsHeight) != 0 &&
                    (g_pAppManager->GetClientExoApp()->GetAllowHighMonitorFrequency() !=
                         0 ||
                     (float)cDevMode.dmDisplayFrequency <=
                         (float)CClientExoAppInternal::VIDEO_MAX_STANDARD_REFRESH_RATE))
                {
                    CSWGuiButton* pButton = new CSWGuiButton;
                    pButton->Initialize(pProto->m_cExtent, pProto);
                    sText.Format("%d x %d @ %d Hz", cDevMode.dmPelsWidth,
                                 cDevMode.dmPelsHeight,
                                 cDevMode.dmDisplayFrequency);
                    pButton->m_cText.m_cParams.SetText(sText);
                    pButton->m_nIndex = nMode;
                    pButton->AddEvent(
                        GUIEVENT_ACTIVATE, this,
                        (CSWGuiHandler)&CSWGuiOptionsResolution::
                            OnResolutionChosen);
                    lstControls.Add(pButton);
                    if (cDevMode.dmDisplayFrequency ==
                        g_nDesiredFullScreenRefreshRate)
                    {
                        if (cDevMode.dmPelsWidth == g_nScreenWidth &&
                            cDevMode.dmPelsHeight == g_nScreenHeight)
                        {
                            pSelected = pButton;
                        }
                    }
                }
            }
            nMode++;
        }
        m_lbResolutions.AddControls(lstControls, 0, 1, 0);
        if (pSelected != NULL)
        {
            m_lbResolutions.SetSelectedControl(pSelected, FALSE);
        }
    }
    m_bResolutionChanged = FALSE;
}
#endif
// PC 0x006DF2C0
void CSWGuiOptionsGraphicsAdvanced::SetAnisotropyText()
{
    switch (m_nAnisotropy)
    {
    case 1:
        m_btnAnisotropy.m_cText.m_cParams.SetStrRef(49079);
        break;
    case 2:
        m_btnAnisotropy.m_cText.m_cParams.SetStrRef(49080);
        break;
    case 4:
        m_btnAnisotropy.m_cText.m_cParams.SetStrRef(49081);
        break;
    case 8:
        m_btnAnisotropy.m_cText.m_cParams.SetStrRef(49082);
        break;
    case 16:
        m_btnAnisotropy.m_cText.m_cParams.SetStrRef(49083);
        break;
    }
    m_btnAnisotropyLeft.SetVisible(TRUE);
    m_btnAnisotropyRight.SetVisible(TRUE);
    if (m_nAnisotropy <= 1)
    {
        m_btnAnisotropyLeft.SetVisible(FALSE);
    }
    else if (m_nAnisotropy >= AurQueryMaximumAnisotropy() ||
             m_nAnisotropy >= 16)
    {
        m_btnAnisotropyRight.SetVisible(FALSE);
    }
    m_bChanged = TRUE;
}
// PC 0x006DF390
void CSWGuiOptionsGraphicsAdvanced::SetDescription(unsigned long nStrRef)
{
    m_lblDescription.m_cText.m_cParams.SetStrRef(nStrRef);
    CExoString sText(m_lblDescription.m_cText.m_cParams.m_sText);
    m_lbDescription.ClearItems();
    CSWGuiExtent cExtent = m_lblDescription.m_cExtent;
    if (sText.GetLength() > 0)
    {
        cExtent.m_nHeight = m_lblDescription.m_cText.GetIdealHeight();
    }
    else
    {
        cExtent.m_nHeight = m_lblDescription.m_cText.GetFontHeight();
    }
    m_lblDescription.SetExtent(cExtent);
    CSWGuiControl* pControl = &m_lblDescription;
    m_lbDescription.AddControls(&pControl, 1, 0, 0, 0);
    m_lbDescription.SetSelectedControl(&m_lblDescription, FALSE);
}
// PC 0x006DF480
void CSWGuiOptionsGraphicsAdvanced::SetUpOptions()
{
    CClientOptions* pOptions =
        g_pAppManager->GetClientExoApp()->GetClientOptions();
    if (pOptions != NULL)
    {
        if (AurCheckFrameBufferModificationsAvailable())
        {
            int nFrameBuffer = pOptions->m_nFrameBuffer;
            m_bFrameBuffer = nFrameBuffer;
            CSWGuiButtonToggle* pToggle = m_cbFrameBuffer.AsButtonToggle();
            pToggle->m_bIsSelected = nFrameBuffer;
        }
        else
        {
            CSWGuiButtonToggle* pToggle = m_cbFrameBuffer.AsButtonToggle();
            pToggle->m_bIsSelected = 0;
            m_cbFrameBuffer.SetEnabled(FALSE);
            m_bFrameBuffer = FALSE;
        }
        int nAnisotropy = pOptions->m_nAnisotropy;
        m_nAnisotropy = nAnisotropy;
        if (AurCheckSoftShadowsAvailable())
        {
            int nSoftShadows = pOptions->m_nSoftShadows;
            m_bSoftShadows = nSoftShadows;
            CSWGuiButtonToggle* pToggle = m_cbSoftShadows.AsButtonToggle();
            pToggle->m_bIsSelected = nSoftShadows;
        }
        else
        {
            CSWGuiButtonToggle* pToggle = m_cbSoftShadows.AsButtonToggle();
            pToggle->m_bIsSelected = 0;
            m_cbSoftShadows.SetEnabled(FALSE);
            m_bSoftShadows = FALSE;
        }
        int nVSync = pOptions->m_nVSync;
        m_bVSync = nVSync;
        CSWGuiButtonToggle* pToggle = m_cbVSync.AsButtonToggle();
        pToggle->m_bIsSelected = nVSync;
        m_nAntiAlias = pOptions->m_nAntiAlias;
        m_nTexQual = pOptions->m_nTexQual;
    }
    SetAntiAliasText();
    SetAnisotropyText();
    C2DA* p2DA = new C2DA("texpacks", FALSE);
    if (p2DA != NULL)
    {
        if (!p2DA->Load2DArray())
        {
            delete p2DA;
            return;
        }
        m_nMaxTexQual = p2DA->m_nNumRows - 1;
        p2DA->Unload2DArray();
        delete p2DA;
        SetTexQualText();
    }
}
// PC 0x006E0CF0
void CSWGuiOptionsResolution::HandleInputEvent(int nEvent, int nState)
{
    if (nState != 0)
    {
        switch (nEvent)
        {
        case 40:
        case 46:
            m_pManager->PlayGuiSound(CSWGuiManager::GUISOUND_CLICK);
            m_pManager->PopModalPanel();
            m_bDeferredRemoval = 0;
            m_nExitState = EXITSTATE_DELETE;
            if (m_bResolutionChanged)
            {
                CExoIni cIni;
                CExoString sValue;
                {
                    BOOL bRead = cIni.ReadIniEntry(
                        sValue, ".\\swkotor.ini", "Graphics Options",
                        "Disable Vertex Buffer Objects");
                    if (bRead && sValue.AsINT() == 1)
                    {
                        AurDisableVertexBufferObjects();
                    }
                }
                ReInitAurora(g_nScreenWidth, g_nScreenHeight, g_nBitsPerPixel,
                             g_pAurora->FullScreen(), TRUE);
                {
                    BOOL bRead = cIni.ReadIniEntry(sValue, ".\\swkotor.ini",
                                                  "Graphics Options",
                                                  "Disable Write-Only VBO");
                    if (bRead)
                    {
                        if (sValue.AsINT() == 1)
                        {
                            AurDisableVertexBufferObjectsWriteOnly();
                        }
                        else
                        {
                            AurEnableVertexBufferObjectsWriteOnly();
                        }
                    }
                }
                m_bResolutionChanged = FALSE;
            }
            break;
        case 39:
            m_pManager->PlayGuiSound(CSWGuiManager::GUISOUND_CLICK);
            OnResolutionChosen(NULL);
            break;
        }
    }
    return CSWGuiPanel::HandleInputEvent(nEvent, nState);
}

#ifndef _XBOX
void CSWGuiOptionsResolution::OnResolutionChosen(CSWGuiControl* pControl)  // PC 0x006DF690
{
    if (pControl == NULL || pControl->m_bSelected != 0)
    {
        DWORD nMode = m_lbResolutions.GetSelectedControl()->m_nIndex;
        DEVMODE cDevMode;
        memset(&cDevMode, 0, sizeof(cDevMode));
        cDevMode.dmSize = 156;
        if (EnumDisplaySettings(0, nMode, &cDevMode))
        {
            g_nDesiredFullScreenRefreshRate = cDevMode.dmDisplayFrequency;
        }
        if (g_pAppManager->GetClientExoApp()->SetVideoMode(nMode) != 0)
        {
            CExoString sValue;
            CExoIni cIni;
            sValue.Format("%d", g_nScreenWidth);
            cIni.WriteIniEntry(sValue, ".\\swkotor.ini", "Graphics Options", "Width");
            sValue.Format("%d", g_nScreenHeight);
            cIni.WriteIniEntry(sValue, ".\\swkotor.ini", "Graphics Options", "Height");
            sValue.Format("%d", g_nDesiredFullScreenRefreshRate);
            cIni.WriteIniEntry(sValue, ".\\swkotor.ini", "Graphics Options", "RefreshRate");
        }
        m_pManager->PopModalPanel();
        m_bDeferredRemoval = 0;
        m_nExitState = EXITSTATE_DELETE;
        m_bResolutionChanged = TRUE;
        g_pGuiMan->ReloadToolTipPanel();
    }
}
#endif
#endif  // PC 0x006DF9B0  Xbox 0x001180F0

void CSWGuiOptionsSound::OnMoveVolumeSlider(CSWGuiControl* pControl)
{
    int nMax = pControl->AsSlider()->m_nMaxValue;
    int nValue = pControl->AsSlider()->m_nCurValue;
#ifdef _XBOX
    float fVolume = (float)nValue / (float)nMax;
#else
    float fVolume = (double)nValue / (double)nMax;
#endif
    if (pControl == &m_sldMusic)
    {
        g_pExoSound->SetMusicVolume(fVolume, FALSE);
        g_pAppManager->GetClientExoApp()->GetClientOptions()->m_nMusicVolume =
            nValue;
    }
    else if (pControl == &m_sldVoice)
    {
        g_pExoSound->SetDialogVolume(fVolume);
        g_pAppManager->GetClientExoApp()->GetClientOptions()->m_nVoiceVolume =
            nValue;
    }
    else if (pControl == &m_sldEffects)
    {
        g_pExoSound->SetSoundEffectVolume(fVolume);
        g_pAppManager->GetClientExoApp()->GetClientOptions()
            ->m_nSoundEffectsVolume = nValue;
    }
    else if (pControl == &m_sldMovie)
    {
        g_pAppManager->GetClientExoApp()->GetClientOptions()->m_nMovieVolume =
            nValue;
    }
}
// PC 0x006DFAA0  Xbox 0x00118800
void CSWGuiOptionsSound::OnEnterSlider(CSWGuiControl* pControl)
{
#ifdef _XBOX
    int bSlider = FALSE;
    if (pControl == &m_sldGamma)
    {
        SetDescription(42310);
        bSlider = TRUE;
    }
    else if (pControl == &m_sldMusic)
    {
        SetDescription(42311);
        bSlider = TRUE;
    }
    else if (pControl == &m_sldVoice)
    {
        SetDescription(42312);
        bSlider = TRUE;
    }
    else if (pControl == &m_sldEffects)
    {
        SetDescription(42313);
        bSlider = TRUE;
    }
    else if (pControl == &m_sldMovie)
    {
        SetDescription(47921);
        bSlider = TRUE;
    }
    m_lblY.SetVisible(bSlider);
    m_lblDefault.SetVisible(bSlider);
#else
    SetDescription(pControl->m_nIndex);
#endif
    CSWGuiImageParams* pParams = &pControl->AsSlider()->m_cImage.m_cParams;
    pParams->m_bPulsing = 1;
}
// PC 0x006E0F50  Xbox 0x00118200
void CSWGuiOptionsSound::OnDefault(CSWGuiControl* pControl)
{
    if (pControl->m_bSelected != 0)
    {
#ifdef _XBOX
        m_pManager->PlayGuiSound(pControl->m_nClickSound);
        CSWGuiControl* pSlider = &m_sldGamma;
        if (pControl == pSlider)
        {
            g_pAppManager->GetClientExoApp()->GetClientOptions()->SetDefaultVideoOptions();
            pSlider->AsSlider()->SetCurValue(
                g_pAppManager->GetClientExoApp()->GetClientOptions()->m_nBrightness);
            g_pAurora->ResetGammaRamp(
                g_pAppManager->GetClientExoApp()->GetClientOptions()->GetGammaSetting(), FALSE);
            return;
        }
        if (pControl == (pSlider = &m_sldMusic))
        {
            g_pAppManager->GetClientExoApp()->GetClientOptions()->m_nMusicVolume = 85;
        }
        else if (pControl == (pSlider = &m_sldVoice))
        {
            g_pAppManager->GetClientExoApp()->GetClientOptions()->m_nVoiceVolume = 85;
        }
        else if (pControl == (pSlider = &m_sldEffects))
        {
            g_pAppManager->GetClientExoApp()->GetClientOptions()->m_nSoundEffectsVolume = 85;
        }
        else if (pControl == (pSlider = &m_sldMovie))
        {
            g_pAppManager->GetClientExoApp()->GetClientOptions()->m_nMovieVolume = 85;
        }
        else
        {
            return;
        }
        pSlider->AsSlider()->SetCurValue(85);
        OnMoveVolumeSlider(pSlider);
#else
        CClientOptions* pOptions =
            g_pAppManager->GetClientExoApp()->GetClientOptions();
        pOptions->SetDefaultSoundOptions();
        SetUpOptions();
#endif
    }
}
// PC 0x006DFAD0
void CSWGuiOptionsSound::SetUpOptions()
{
    CClientOptions* pOptions =
        g_pAppManager->GetClientExoApp()->GetClientOptions();
    if (pOptions != NULL)
    {
        m_sldMusic.SetCurValue(pOptions->m_nMusicVolume);
        m_sldVoice.SetCurValue(pOptions->m_nVoiceVolume);
        m_sldEffects.SetCurValue(pOptions->m_nSoundEffectsVolume);
        m_sldMovie.SetCurValue(pOptions->m_nMovieVolume);
        OnMoveVolumeSlider(&m_sldMusic);
        OnMoveVolumeSlider(&m_sldVoice);
        OnMoveVolumeSlider(&m_sldEffects);
        OnMoveVolumeSlider(&m_sldMovie);
    }
}
// PC 0x006E0F80
void CSWGuiOptionsSoundAdvanced::HandleInputEvent(int nEvent, int nState)
{
    if (nState != 0)
    {
        switch (nEvent)
        {
        case GUIEVENT_PANEL_CLICK:
            m_pManager->PlayGuiSound(CSWGuiManager::GUISOUND_CLICK);
            break;
        case GUIEVENT_CANCEL:
        case GUIEVENT_CANCEL_ALTERNATE:
            m_pManager->PlayGuiSound(CSWGuiManager::GUISOUND_CLICK);
            if (m_bDiscard)
            {
                m_bDiscard = FALSE;
            }
            else
            {
                SetNewOptions();
                if (m_bChanged)
                {
                    CClientOptions* pOptions =
                        g_pAppManager->GetClientExoApp()->GetClientOptions();
                    int nEAXFlags = pOptions->m_nEAXFlags;
#ifndef _XBOX
                    g_pExoSound->ReInitialize(m_nEAXMode,
                                              nEAXFlags == 0);
#endif
                    CExoIni cIni;
                    CExoString sValue;
                    sValue.Format("%d", g_pExoSound->GetEAX());
                    {
                        cIni.WriteIniEntry(sValue, ".\\swkotor.ini",
                                           "Sound Options", "EAX");
                    }
                    CClientExoApp* pApp = g_pAppManager->GetClientExoApp();
                    unsigned char nEAX = g_pExoSound->GetEAX();
                    pApp->GetClientOptions()->m_nEAXMode = nEAX;
                    CClientOptions* pOptions2 =
                        g_pAppManager->GetClientExoApp()->GetClientOptions();
                    int nSavedEAXFlags = pOptions2->m_nEAXFlags;
                    sValue.Format("%d", nSavedEAXFlags);
                    {
                        cIni.WriteIniEntry(sValue, ".\\swkotor.ini",
                                           "Sound Options", "Force Software");
                    }
                }
            }
            m_bChanged = FALSE;
            m_pManager->PopModalPanel();
            m_bDeferredRemoval = 0;
            m_nExitState = EXITSTATE_DELETE;
            break;
        case GUIEVENT_SCROLL_UP:
            m_lbDescription.HandleInputEvent(GUIEVENT_UP, 1);
            break;
        case GUIEVENT_SCROLL_DOWN:
            m_lbDescription.HandleInputEvent(GUIEVENT_DOWN, 1);
            break;
        }
    }
    return CSWGuiPanel::HandleInputEvent(nEvent, nState);
}
// PC 0x006DFB60
void CSWGuiOptionsSoundAdvanced::SetNewOptions()
{
    if (g_pAppManager->GetClientExoApp()->GetClientOptions() != NULL)
    {
        unsigned char nMode = m_nEAXMode;
        g_pAppManager->GetClientExoApp()->GetClientOptions()->m_nEAXMode = nMode;
        int nFlags = m_bForceSoftware;
        g_pAppManager->GetClientExoApp()->GetClientOptions()->m_nEAXFlags =
            nFlags;
    }
}
// PC 0x006DFBB0
void CSWGuiOptionsSoundAdvanced::OnEAXLeft(CSWGuiControl* pControl)
{
    if (pControl->m_bSelected != 0)
    {
        if (m_nEAXMode > 0)
        {
            m_nEAXMode--;
            SetEAXText();
            m_pManager->PlayGuiSound(CSWGuiManager::GUISOUND_SELECTION);
            m_bChanged = TRUE;
        }
    }
}
// PC 0x006DFBF0
void CSWGuiOptionsSoundAdvanced::OnEAXRight(CSWGuiControl* pControl)
{
    if (pControl->m_bSelected != 0)
    {
        int nBest;
#ifdef _XBOX
        nBest = 3;
#else
        if (g_pExoSound->GetBestEAXAvailable() > 3)
        {
            nBest = 3;
        }
        else
        {
            nBest = g_pExoSound->GetBestEAXAvailable();
        }
#endif
        if (m_nEAXMode != nBest)
        {
            m_nEAXMode++;
            SetEAXText();
            m_pManager->PlayGuiSound(CSWGuiManager::GUISOUND_SELECTION);
            m_bChanged = TRUE;
        }
    }
}
// PC 0x006DFC50
void CSWGuiOptionsSoundAdvanced::OnForceSoftware(CSWGuiControl* pControl)
{
    if (pControl->m_bSelected != 0)
    {
        BOOL bForce = (m_bForceSoftware == FALSE);
        m_bForceSoftware = bForce;
        EnableEAXControls(bForce == FALSE);
        m_bChanged = TRUE;
    }
}
// PC 0x006E1270
void CSWGuiOptionsSoundAdvanced::OnDefault(CSWGuiControl* pControl)
{
    if (pControl->m_bSelected != 0)
    {
        CClientOptions* pOptions =
            g_pAppManager->GetClientExoApp()->GetClientOptions();
        pOptions->SetDefaultAdvancedSoundOptions();
        SetUpOptions();
        m_bChanged = TRUE;
    }
}
// PC 0x006DFC90
void CSWGuiOptionsSoundAdvanced::SetUpOptions()
{
    CClientOptions* pOptions =
        g_pAppManager->GetClientExoApp()->GetClientOptions();
    if (pOptions != NULL)
    {
        m_nEAXMode = pOptions->m_nEAXMode;
        SetEAXText();
        BOOL bForceSoftware = pOptions->m_nEAXFlags;
        m_bForceSoftware = bForceSoftware;
        CSWGuiButtonToggle* pToggle = m_cbForceSoftware.AsButtonToggle();
        pToggle->m_bIsSelected = bForceSoftware;
        EnableEAXControls(pOptions->m_nEAXFlags == 0);
    }
    m_bChanged = FALSE;
}
// PC 0x006DFD10
void CSWGuiOptionsMouse::OnRevMouseButtons(CSWGuiControl* pControl)
{
    int bSelected = pControl->m_bSelected;
    if (bSelected != FALSE)
    {
        CExoString sValue;
        CExoIni cIni;
        BOOL bReverse = g_pAppManager->GetClientExoApp()->GetClientOptions()
                           ->m_bReverseMouseButtons;
        CClientOptions* pOptions =
            g_pAppManager->GetClientExoApp()->GetClientOptions();
        pOptions->m_bReverseMouseButtons = (bReverse == FALSE);
        int nReverse = g_pAppManager->GetClientExoApp()->GetClientOptions()
                           ->m_bReverseMouseButtons;
        sValue.Format("%d", nReverse);
        CExoString sKey("Reverse Mouse Buttons");
        CExoString sSection("Game Options");
        CExoString sFile(".\\swkotor.ini");
        cIni.WriteIniEntry(sValue, sFile, sSection, sKey);
    }
}
// PC 0x006DFE60
void CSWGuiOptionsMouse::OnEnterRevMouseButtons(CSWGuiControl* pControl)
{
    SetDescription(48450);
}
// PC 0x006E12B0
void CSWGuiOptionsMouse::OnDefault(CSWGuiControl* pControl)
{
    if (pControl->m_bSelected != 0)
    {
        CClientOptions* pOptions =
            g_pAppManager->GetClientExoApp()->GetClientOptions();
        pOptions->SetDefaultMouseOptions();
        SetUpOptions();
    }
}
// PC 0x006E2A70  Xbox 0x00119380
CSWGuiOptionsFeedback::CSWGuiOptionsFeedback(CSWGuiManager* pManager)
    : CSWGuiPanel(pManager)
{
#ifdef _XBOX
    StartLoadFromLayout("optfeedback");
    InitControl(m_aCheckboxes[0], "CB_HIDE", TRUE);
    InitControl(m_aCheckboxes[1], "CB_TUTORIAL", TRUE);
    InitControl(m_aCheckboxes[2], "CB_SUBTITLES", TRUE);
    InitControl(m_aCheckboxes[3], "CB_MINIMAP", TRUE);
    InitControl(m_aCheckboxes[4], "CB_RUMBLE", TRUE);
    InitControl(m_aCheckboxes[5], "CB_FLOATY", TRUE);
    InitControl(m_aCheckboxes[6], "CB_SUMMARY", TRUE);
    InitControl(m_lblA, "LBL_A", TRUE);
    InitControl(m_lblSelect, "LBL_SELECT", TRUE);
    InitControl(m_lblB, "LBL_B", TRUE);
    InitControl(m_lblBack, "LBL_BACK", TRUE);
    InitControl(m_lblTitle, "LBL_TITLE", TRUE);
    InitControl(m_lblRAnalog, "LBL_RANALOG", TRUE);
    InitControl(m_lbDescription, "LB_DESC", TRUE);
    m_lbDescription.m_nSelectSound = CSWGuiManager::GUISOUND_SELECTION;
    StopLoadFromLayout();
    CSWGuiLabel* pProtoLabel = (CSWGuiLabel*)m_lbDescription.m_pProtoItem;
    m_lblDescription.Initialize(pProtoLabel->m_cExtent, pProtoLabel, 1.0f);
    m_aCheckboxes[0].AddEvent(39, this,
                              (CSWGuiHandler)&CSWGuiOptionsFeedback::OnHide);
    m_aCheckboxes[1].AddEvent(39, this,
                              (CSWGuiHandler)&CSWGuiOptionsFeedback::OnTutorial);
    m_aCheckboxes[2].AddEvent(39, this,
                              (CSWGuiHandler)&CSWGuiOptionsFeedback::OnSubtitles);
    m_aCheckboxes[3].AddEvent(39, this,
                              (CSWGuiHandler)&CSWGuiOptionsFeedback::OnMiniMap);
    m_aCheckboxes[4].AddEvent(39, this,
                              (CSWGuiHandler)&CSWGuiOptionsFeedback::OnRumble);
    m_aCheckboxes[5].AddEvent(39, this,
                              (CSWGuiHandler)&CSWGuiOptionsFeedback::OnFloaty);
    m_aCheckboxes[6].AddEvent(39, this,
                              (CSWGuiHandler)&CSWGuiOptionsFeedback::OnSummary);
    m_aCheckboxes[0].AddEvent(45, this,
                              (CSWGuiHandler)&CSWGuiOptionsFeedback::OnHide);
    m_aCheckboxes[1].AddEvent(45, this,
                              (CSWGuiHandler)&CSWGuiOptionsFeedback::OnTutorial);
    m_aCheckboxes[2].AddEvent(45, this,
                              (CSWGuiHandler)&CSWGuiOptionsFeedback::OnSubtitles);
    m_aCheckboxes[3].AddEvent(45, this,
                              (CSWGuiHandler)&CSWGuiOptionsFeedback::OnMiniMap);
    m_aCheckboxes[4].AddEvent(45, this,
                              (CSWGuiHandler)&CSWGuiOptionsFeedback::OnRumble);
    m_aCheckboxes[5].AddEvent(45, this,
                              (CSWGuiHandler)&CSWGuiOptionsFeedback::OnFloaty);
    m_aCheckboxes[6].AddEvent(45, this,
                              (CSWGuiHandler)&CSWGuiOptionsFeedback::OnSummary);
    for (int i = 0; i < 7; i++)
    {
        m_aCheckboxes[i].AddEvent(
            0, this, (CSWGuiHandler)&CSWGuiOptionsFeedback::OnEnterSlot);
    }
    CSWGuiPanel* pPanel = this;
    pPanel->SetActiveControl(&m_aCheckboxes[0], FALSE);
    CClientOptions* pOptions =
        g_pAppManager->GetClientExoApp()->GetClientOptions();
    if (pOptions != NULL)
    {
        unsigned BOOL bHide = pOptions->m_bHideUnequippable;
        CSWGuiButtonToggle* pToggle0 = m_aCheckboxes[0].AsButtonToggle();
        pToggle0->m_bIsSelected = bHide;
        unsigned BOOL bTutorial = pOptions->m_bTutorialPopups;
        CSWGuiButtonToggle* pToggle1 = m_aCheckboxes[1].AsButtonToggle();
        pToggle1->m_bIsSelected = bTutorial;
        unsigned BOOL bSubtitles = pOptions->m_bSubtitles;
        CSWGuiButtonToggle* pToggle2 = m_aCheckboxes[2].AsButtonToggle();
        pToggle2->m_bIsSelected = bSubtitles;
        unsigned BOOL bMiniMap = pOptions->m_bMiniMap;
        CSWGuiButtonToggle* pToggle3 = m_aCheckboxes[3].AsButtonToggle();
        pToggle3->m_bIsSelected = bMiniMap;
        unsigned BOOL bFloaty = pOptions->m_bShowFloaty;
        CSWGuiButtonToggle* pToggle5 = m_aCheckboxes[5].AsButtonToggle();
        pToggle5->m_bIsSelected = bFloaty;
        unsigned BOOL bRumble = pOptions->m_bFloatingNumbers;
        CSWGuiButtonToggle* pToggle4 = m_aCheckboxes[4].AsButtonToggle();
        pToggle4->m_bIsSelected = bRumble;
        unsigned BOOL bSummary = pOptions->m_bStatusSummary;
        CSWGuiButtonToggle* pToggle6 = m_aCheckboxes[6].AsButtonToggle();
        pToggle6->m_bIsSelected = bSummary;
    }
#else
    StartLoadFromLayout("optfeedback");
    InitControl(m_lbOptions, "LB_OPTIONS", TRUE);
    InitControl(m_lblTitle, "LBL_TITLE", TRUE);
    InitControl(m_lbDescription, "LB_DESC", TRUE);
    m_lbDescription.m_nSelectSound = CSWGuiManager::GUISOUND_SELECTION;
    InitControl(m_btnBack, "BTN_BACK", TRUE);
    InitControl(m_btnDefault, "BTN_DEFAULT", TRUE);
    StopLoadFromLayout();
    PopulateOptionsListbox();
    CSWGuiLabel* pProtoLabel = (CSWGuiLabel*)m_lbDescription.m_pProtoItem;
    m_lblDescription.Initialize(pProtoLabel->m_cExtent, pProtoLabel, 1.0f);
    CSWGuiButton* pDefault = &m_btnDefault;
    pDefault->AddEvent(39, this,
                       (CSWGuiHandler)&CSWGuiOptionsFeedback::OnDefault);
    pDefault->m_bFocusable = 0;
    pDefault->AddEvent(45, this,
                       (CSWGuiHandler)&CSWGuiOptionsFeedback::OnDefault);
    CSWGuiButton* pBack = &m_btnBack;
    pBack->m_bFocusable = 0;
    pBack->AddEvent(GUIEVENT_ACTIVATE, this, (CSWGuiHandler)&CSWGuiPanel::OnBButtonPressed);
    SetActiveControl(&m_lbOptions, FALSE);
    SetActiveButton(OPTION_HIDE_UNEQUIPPABLE);
    SetUpOptions();
#endif
}

#ifndef _XBOX
void CSWGuiOptionsGraphics::OnAdvanced(CSWGuiControl* pControl)  // PC 0x006E2CF0
{
    int bSelected = pControl->m_bSelected;
    if (bSelected != FALSE)
    {
        CSWGuiOptionsGraphicsAdvanced* pPanel =
            new CSWGuiOptionsGraphicsAdvanced(GetManager(), this);
        m_pManager->AddPanel(pPanel, CSWGuiManager::PANEL_MODE_MODAL, TRUE);
    }
}
#endif
// PC 0x006E2D70
void CSWGuiOptionsSound::OnAdvanced(CSWGuiControl* pControl)
{
    int bSelected = pControl->m_bSelected;
    if (bSelected != FALSE)
    {
        CSWGuiOptionsSoundAdvanced* pPanel =
            new CSWGuiOptionsSoundAdvanced(GetManager());
        m_pManager->AddPanel(pPanel, CSWGuiManager::PANEL_MODE_MODAL, TRUE);
    }
}
// PC 0x006DFE70
void CSWGuiOptionsMouse::SetUpOptions()
{
    CClientOptions* pOptions =
        g_pAppManager->GetClientExoApp()->GetClientOptions();
    if (pOptions != NULL)
    {
        unsigned char nSensitivity = pOptions->m_nMouseSensitivity;
        m_sldMouseSen.AsSlider()->SetCurValue(nSensitivity);
        BOOL bReverse = pOptions->m_bReverseMouseButtons;
        CSWGuiButtonToggle* pToggle = m_cbRevButtons.AsButtonToggle();
        pToggle->m_bIsSelected = bReverse;
    }
}
// PC 0x006DFEE0
void CSWGuiOptionsMouse::OnMoveMouseSenSlider(CSWGuiControl* pControl)
{
    pControl->AsSlider();
    int nValue = pControl->AsSlider()->m_nCurValue;
    g_pAppManager->GetClientExoApp()->GetClientOptions()->m_nMouseSensitivity =
        nValue;
}
// PC 0x006DFF10  Xbox 0x00118630
void CSWGuiOptionsMain::HandleInputEvent(int nEvent, int nState)
{
    if (nState != 0)
    {
        switch (nEvent)
        {
        case 45:
            m_pManager->PlayGuiSound(CSWGuiManager::GUISOUND_CLICK);
            break;
        case 40:
        case 46:
            m_pManager->PlayGuiSound(CSWGuiManager::GUISOUND_CLICK);
            m_pManager->PopModalPanel();
#ifdef _XBOX
            m_pManager->RemovePanel(this);
#else
            m_bDeferredRemoval = 0;
            m_nExitState = EXITSTATE_DELETE;
#endif
            ClosePanel();
            break;
#ifndef _XBOX
        case 57:
            m_lbDescription.HandleInputEvent(GUIEVENT_UP, 1);
            break;
        case 58:
            m_lbDescription.HandleInputEvent(GUIEVENT_DOWN, 1);
            break;
#endif
        }
    }
    return CSWGuiPanel::HandleInputEvent(nEvent, nState);
}
// Dead code: not in the PC executable
void CSWGuiOptionsMain::SetActiveButton(int nOption)
{
    if (nOption >= 0 && nOption < 6)
    {
        SetActiveControl(&m_btnOptions[nOption], FALSE);
    }
}
// PC 0x006E0010  Xbox 0x001186A0
void CSWGuiOptionsMain::OnEnterSlot(CSWGuiControl* pControl)
{
#ifdef _XBOX
    int nSlot = -1;
    int i = 0;
    CSWGuiButton* pButton = m_btnOptions;
    do
    {
        if (nSlot != -1)
        {
            break;
        }
        if (pControl == pButton)
        {
            nSlot = i;
        }
        i++;
        pButton++;
    } while (i < 5);
    switch (nSlot)
    {
    case 0:
        SetDescription(42273);
        break;
    case 1:
        SetDescription(42274);
        break;
    case 2:
        SetDescription(42275);
        break;
    case 3:
        SetDescription(42276);
        break;
    case 4:
        SetDescription(42277);
        break;
    }
#else
    SetDescription(pControl->m_nIndex);
#endif
}

#ifndef _XBOX
CSWGuiOptionsFeedback::~CSWGuiOptionsFeedback()  // PC 0x006E0020  Xbox 0x00119A60
{
}
#endif

#ifndef _XBOX
void CSWGuiOptionsFeedback::PopulateOptionsListbox()  // PC 0x006E1300
{
    CSWGuiControl* pProto = m_lbOptions.m_pProtoItem;
    CExoArrayList<CSWGuiControl*> lstControls;
    CClientOptions* pOptions =
        g_pAppManager->GetClientExoApp()->GetClientOptions();
    if (pOptions == NULL)
    {
        return;
    }
    for (int i = 0; i < OPTION_COUNT; i++)
    {
        CSWGuiOptionsCheckbox* pCheckbox = new CSWGuiOptionsCheckbox;
        pCheckbox->Initialize(pProto->m_cExtent, (CSWGuiButtonToggle*)pProto);
        pCheckbox->AddEvent(GUIEVENT_MOUSE_ENTER, this,
                            (CSWGuiHandler)&CSWGuiOptionsFeedback::OnEnterSlot);
        switch (i)
        {
        case OPTION_HIDE_UNEQUIPPABLE:
            pCheckbox->m_cText.m_cParams.SetStrRef(STRREF_HIDE_UNEQUIPPABLE_LABEL);
            pCheckbox->m_nIndex = STRREF_HIDE_UNEQUIPPABLE_DESCRIPTION;
            pCheckbox->AddEvent(GUIEVENT_ACTIVATE, this,
                                (CSWGuiHandler)&CSWGuiOptionsFeedback::OnHide);
            pCheckbox->AddEvent(GUIEVENT_ACCEPT, this,
                                (CSWGuiHandler)&CSWGuiOptionsFeedback::OnHide);
            break;
        case OPTION_TUTORIAL_POPUPS:
            pCheckbox->m_cText.m_cParams.SetStrRef(STRREF_TUTORIAL_POPUPS_LABEL);
            pCheckbox->m_nIndex = STRREF_TUTORIAL_POPUPS_DESCRIPTION;
            pCheckbox->AddEvent(
                GUIEVENT_ACTIVATE, this, (CSWGuiHandler)&CSWGuiOptionsFeedback::OnTutorial);
            pCheckbox->AddEvent(
                GUIEVENT_ACCEPT, this, (CSWGuiHandler)&CSWGuiOptionsFeedback::OnTutorial);
            break;
        case OPTION_SUBTITLES:
            pCheckbox->m_cText.m_cParams.SetStrRef(STRREF_SUBTITLES_LABEL);
            pCheckbox->m_nIndex = STRREF_SUBTITLES_DESCRIPTION;
            pCheckbox->AddEvent(
                GUIEVENT_ACTIVATE, this, (CSWGuiHandler)&CSWGuiOptionsFeedback::OnSubtitles);
            pCheckbox->AddEvent(
                GUIEVENT_ACCEPT, this, (CSWGuiHandler)&CSWGuiOptionsFeedback::OnSubtitles);
            break;
        case OPTION_MINI_MAP:
            pCheckbox->m_cText.m_cParams.SetStrRef(STRREF_MINI_MAP_LABEL);
            pCheckbox->m_nIndex = STRREF_MINI_MAP_DESCRIPTION;
            pCheckbox->AddEvent(
                GUIEVENT_ACTIVATE, this, (CSWGuiHandler)&CSWGuiOptionsFeedback::OnMiniMap);
            pCheckbox->AddEvent(
                GUIEVENT_ACCEPT, this, (CSWGuiHandler)&CSWGuiOptionsFeedback::OnMiniMap);
            break;
        case OPTION_FLOATING_NUMBERS:
            pCheckbox->m_cText.m_cParams.SetStrRef(STRREF_FLOATING_NUMBERS_LABEL);
            pCheckbox->m_nIndex = STRREF_FLOATING_NUMBERS_DESCRIPTION;
            pCheckbox->AddEvent(
                GUIEVENT_ACTIVATE, this, (CSWGuiHandler)&CSWGuiOptionsFeedback::OnFloaty);
            pCheckbox->AddEvent(
                GUIEVENT_ACCEPT, this, (CSWGuiHandler)&CSWGuiOptionsFeedback::OnFloaty);
            break;
        case OPTION_STATUS_SUMMARY:
            pCheckbox->m_cText.m_cParams.SetStrRef(STRREF_STATUS_SUMMARY_LABEL);
            pCheckbox->m_nIndex = STRREF_STATUS_SUMMARY_DESCRIPTION;
            pCheckbox->AddEvent(
                GUIEVENT_ACTIVATE, this, (CSWGuiHandler)&CSWGuiOptionsFeedback::OnSummary);
            pCheckbox->AddEvent(
                GUIEVENT_ACCEPT, this, (CSWGuiHandler)&CSWGuiOptionsFeedback::OnSummary);
            break;
        case OPTION_HIDE_IN_GAME_GUI:
            pCheckbox->m_cText.m_cParams.SetStrRef(STRREF_HIDE_IN_GAME_GUI_LABEL);
            pCheckbox->m_nIndex = STRREF_HIDE_IN_GAME_GUI_DESCRIPTION;
            pCheckbox->AddEvent(
                GUIEVENT_ACTIVATE, this,
                (CSWGuiHandler)&CSWGuiOptionsFeedback::OnHideInGameGUI);
            pCheckbox->AddEvent(
                GUIEVENT_ACCEPT, this,
                (CSWGuiHandler)&CSWGuiOptionsFeedback::OnHideInGameGUI);
            break;
        case OPTION_USE_SMALL_FONTS:
            pCheckbox->m_cText.m_cParams.SetStrRef(STRREF_USE_SMALL_FONTS_LABEL);
            pCheckbox->m_nIndex = STRREF_USE_SMALL_FONTS_DESCRIPTION;
            pCheckbox->AddEvent(
                GUIEVENT_ACTIVATE, this,
                (CSWGuiHandler)&CSWGuiOptionsFeedback::OnUseSmallFont);
            pCheckbox->AddEvent(
                GUIEVENT_ACCEPT, this,
                (CSWGuiHandler)&CSWGuiOptionsFeedback::OnUseSmallFont);
            break;
        case OPTION_ENABLE_TOOLTIPS:
            pCheckbox->m_cText.m_cParams.SetStrRef(STRREF_ENABLE_TOOLTIPS_LABEL);
            pCheckbox->m_nIndex = STRREF_ENABLE_TOOLTIPS_DESCRIPTION;
            pCheckbox->AddEvent(
                GUIEVENT_ACTIVATE, this,
                (CSWGuiHandler)&CSWGuiOptionsFeedback::OnEnableToolTips);
            pCheckbox->AddEvent(
                GUIEVENT_ACCEPT, this,
                (CSWGuiHandler)&CSWGuiOptionsFeedback::OnEnableToolTips);
            break;
        }
        lstControls.Add(pCheckbox);
    }
    CSWGuiListBox* pList = &m_lbOptions;
    pList->ClearItems();
    pList->AddControls(lstControls, 1, 1, 0);
    pList->m_bLooping = 0;
}
#endif

#ifndef _XBOX
void CSWGuiOptionsGraphics::OnResolution(CSWGuiControl* pControl)  // PC 0x006E1660
{
    int bSelected = pControl->m_bSelected;
    CSWGuiOptionsResolution* pPanel = NULL;
    if (bSelected != FALSE)
    {
        CSWGuiOptionsResolution* pNew = new CSWGuiOptionsResolution(GetManager());
        pPanel = pNew;
        pPanel->CenterPanel();
        m_pManager->AddPanel(pPanel, CSWGuiManager::PANEL_MODE_BACKGROUND, TRUE);
    }
}
// PC 0x006E16E0
CSWGuiOptionsGraphicsAdvanced::CSWGuiOptionsGraphicsAdvanced(
    CSWGuiManager* pManager, CSWGuiOptionsGraphics* pGraphics)
    : CSWGuiPanel(pManager)
{
    StartLoadFromLayout("optgraphicsadv");
    InitControl(m_lblTitle, "LBL_TITLE", TRUE);
    InitControl(m_lbDescription, "LB_DESC", TRUE);
    InitControl(m_btnAntiAlias, "BTN_ANTIALIAS", TRUE);
    InitControl(m_btnAntiAliasLeft, "BTN_ANTIALIASLEFT", TRUE);
    InitControl(m_btnAntiAliasRight, "BTN_ANTIALIASRIGHT", TRUE);
    InitControl(m_btnTexQual, "BTN_TEXQUAL", TRUE);
    InitControl(m_btnTexQualLeft, "BTN_TEXQUALLEFT", TRUE);
    InitControl(m_btnTexQualRight, "BTN_TEXQUALRIGHT", TRUE);
    InitControl(m_cbFrameBuffer, "CB_FRAMEBUFF", TRUE);
    InitControl(m_btnAnisotropy, "BTN_ANISOTROPY", TRUE);
    InitControl(m_btnAnisotropyLeft, "BTN_ANISOTROPYLEFT", TRUE);
    InitControl(m_btnAnisotropyRight, "BTN_ANISOTROPYRIGHT", TRUE);
    InitControl(m_cbSoftShadows, "CB_SOFTSHADOWS", TRUE);
    InitControl(m_cbVSync, "CB_VSYNC", TRUE);
    m_btnAntiAlias.m_nIndex = 47971;
    m_btnAntiAliasLeft.m_nIndex = 47971;
    m_btnAntiAliasRight.m_nIndex = 47971;
    m_btnTexQual.m_nIndex = 47965;
    m_btnTexQualLeft.m_nIndex = 47965;
    m_btnTexQualRight.m_nIndex = 47965;
    m_cbFrameBuffer.m_nIndex = 47957;
    m_btnAnisotropy.m_nIndex = 47961;
    m_btnAnisotropyLeft.m_nIndex = 47961;
    m_btnAnisotropyRight.m_nIndex = 47961;
    m_cbSoftShadows.m_nIndex = 47953;
    m_cbVSync.m_nIndex = 47969;
    m_lbDescription.m_nSelectSound = CSWGuiManager::GUISOUND_SELECTION;
    InitControl(m_btnBack, "BTN_BACK", TRUE);
    InitControl(m_btnDefault, "BTN_DEFAULT", TRUE);
    InitControl(m_btnCancel, "BTN_CANCEL", TRUE);
    StopLoadFromLayout();
    CSWGuiLabel* pProtoLabel = (CSWGuiLabel*)m_lbDescription.m_pProtoItem;
    m_lblDescription.Initialize(pProtoLabel->m_cExtent, pProtoLabel, 1.0f);
    m_btnAntiAlias.AddEvent(
        0, this, (CSWGuiHandler)&CSWGuiOptionsGraphicsAdvanced::OnEnterSlot);
    m_btnAntiAliasLeft.AddEvent(
        0, this, (CSWGuiHandler)&CSWGuiOptionsGraphicsAdvanced::OnEnterSlot);
    m_btnAntiAliasRight.AddEvent(
        0, this, (CSWGuiHandler)&CSWGuiOptionsGraphicsAdvanced::OnEnterSlot);
    m_btnTexQual.AddEvent(
        0, this, (CSWGuiHandler)&CSWGuiOptionsGraphicsAdvanced::OnEnterSlot);
    m_btnTexQualLeft.AddEvent(
        0, this, (CSWGuiHandler)&CSWGuiOptionsGraphicsAdvanced::OnEnterSlot);
    m_btnTexQualRight.AddEvent(
        0, this, (CSWGuiHandler)&CSWGuiOptionsGraphicsAdvanced::OnEnterSlot);
    m_cbFrameBuffer.AddEvent(
        0, this, (CSWGuiHandler)&CSWGuiOptionsGraphicsAdvanced::OnEnterSlot);
    m_btnAnisotropy.AddEvent(
        0, this, (CSWGuiHandler)&CSWGuiOptionsGraphicsAdvanced::OnEnterSlot);
    m_btnAnisotropyLeft.AddEvent(
        0, this, (CSWGuiHandler)&CSWGuiOptionsGraphicsAdvanced::OnEnterSlot);
    m_btnAnisotropyRight.AddEvent(
        0, this, (CSWGuiHandler)&CSWGuiOptionsGraphicsAdvanced::OnEnterSlot);
    m_cbSoftShadows.AddEvent(
        0, this, (CSWGuiHandler)&CSWGuiOptionsGraphicsAdvanced::OnEnterSlot);
    m_cbVSync.AddEvent(
        0, this, (CSWGuiHandler)&CSWGuiOptionsGraphicsAdvanced::OnEnterSlot);
    m_btnAntiAliasLeft.AddEvent(
        39, this,
        (CSWGuiHandler)&CSWGuiOptionsGraphicsAdvanced::OnAntiAliasLeft);
    m_btnAntiAliasRight.AddEvent(
        39, this,
        (CSWGuiHandler)&CSWGuiOptionsGraphicsAdvanced::OnAntiAliasRight);
    m_btnTexQualLeft.AddEvent(
        39, this, (CSWGuiHandler)&CSWGuiOptionsGraphicsAdvanced::OnTexQualLeft);
    m_btnTexQualRight.AddEvent(
        39, this,
        (CSWGuiHandler)&CSWGuiOptionsGraphicsAdvanced::OnTexQualRight);
    m_btnAnisotropyLeft.AddEvent(
        39, this,
        (CSWGuiHandler)&CSWGuiOptionsGraphicsAdvanced::OnAnisotropyLeft);
    m_btnAnisotropyRight.AddEvent(
        39, this,
        (CSWGuiHandler)&CSWGuiOptionsGraphicsAdvanced::OnAnisotropyRight);
    m_cbFrameBuffer.AddEvent(
        39, this, (CSWGuiHandler)&CSWGuiOptionsGraphicsAdvanced::OnFrameBuffer);
    m_cbSoftShadows.AddEvent(
        39, this, (CSWGuiHandler)&CSWGuiOptionsGraphicsAdvanced::OnSoftShadows);
    m_cbVSync.AddEvent(39, this,
                       (CSWGuiHandler)&CSWGuiOptionsGraphicsAdvanced::OnVSync);
    SetUpOptions();
    CSWGuiButton* pBack = &m_btnBack;
    pBack->m_bFocusable = 0;
    pBack->AddEvent(GUIEVENT_ACTIVATE, this, (CSWGuiHandler)&CSWGuiPanel::OnBButtonPressed);
    CSWGuiButton* pDefault = &m_btnDefault;
    pDefault->m_bFocusable = 0;
    pDefault->AddEvent(
        39, this, (CSWGuiHandler)&CSWGuiOptionsGraphicsAdvanced::OnDefault);
    CSWGuiButton* pCancel = &m_btnCancel;
    pCancel->m_bFocusable = 0;
    pCancel->AddEvent(
        39, this,
        (CSWGuiHandler)&CSWGuiOptionsGraphicsAdvanced::OnDiscardChanges);
    SetActiveControl(&m_btnAntiAlias, FALSE);
    if (AurQueryAntiAliasingMode(2) == 0 && AurQueryAntiAliasingMode(4) == 0 &&
        AurQueryAntiAliasingMode(6) == 0 && AurQueryAntiAliasingMode(8) == 0)
    {
        m_btnAntiAlias.SetEnabled(FALSE);
        m_btnAntiAlias.m_cText.m_cParams.SetColor(CGuiInGame::DISABLED_TEXT);
        m_btnAntiAliasLeft.SetEnabled(FALSE);
        m_btnAntiAliasRight.SetEnabled(FALSE);
    }
    m_bDiscard = FALSE;
    m_bChanged = FALSE;
    m_pGraphics = pGraphics;
}
#endif
// PC 0x006E20A0
CSWGuiOptionsSoundAdvanced::CSWGuiOptionsSoundAdvanced(CSWGuiManager* pManager)
    : CSWGuiPanel(pManager)
{
    StartLoadFromLayout("optsoundadv");
    InitControl(m_cbForceSoftware, "CB_FORCESOFTWARE", TRUE);
    InitControl(m_btnEAX, "BTN_EAX", TRUE);
    InitControl(m_btnEAXRight, "BTN_EAXRIGHT", TRUE);
    InitControl(m_btnEAXLeft, "BTN_EAXLEFT", TRUE);
    InitControl(m_lblTitle, "LBL_TITLE", TRUE);
    InitControl(m_lbDescription, "LB_DESC", TRUE);
    InitControl(m_btnBack, "BTN_BACK", TRUE);
    InitControl(m_btnDefault, "BTN_DEFAULT", TRUE);
    InitControl(m_btnCancel, "BTN_CANCEL", TRUE);
    m_cbForceSoftware.m_nIndex = 48577;
    m_btnEAX.m_nIndex = 48578;
    m_lbDescription.m_nSelectSound = CSWGuiManager::GUISOUND_SELECTION;
    StopLoadFromLayout();
    CSWGuiLabel* pProtoLabel = (CSWGuiLabel*)m_lbDescription.m_pProtoItem;
    m_lblDescription.Initialize(pProtoLabel->m_cExtent, pProtoLabel, 1.0f);
    m_cbForceSoftware.AddEvent(
        39, this, (CSWGuiHandler)&CSWGuiOptionsSoundAdvanced::OnForceSoftware);
    m_cbForceSoftware.AddEvent(
        45, this, (CSWGuiHandler)&CSWGuiOptionsSoundAdvanced::OnForceSoftware);
    m_cbForceSoftware.AddEvent(
        0, this, (CSWGuiHandler)&CSWGuiOptionsSoundAdvanced::OnEnterOption);
    m_btnEAXLeft.AddEvent(
        39, this, (CSWGuiHandler)&CSWGuiOptionsSoundAdvanced::OnEAXLeft);
    m_btnEAXLeft.AddEvent(
        45, this, (CSWGuiHandler)&CSWGuiOptionsSoundAdvanced::OnEAXLeft);
    m_btnEAXLeft.AddEvent(
        0, this, (CSWGuiHandler)&CSWGuiOptionsSoundAdvanced::OnEnterOption);
    m_btnEAXRight.AddEvent(
        39, this, (CSWGuiHandler)&CSWGuiOptionsSoundAdvanced::OnEAXRight);
    m_btnEAXRight.AddEvent(
        45, this, (CSWGuiHandler)&CSWGuiOptionsSoundAdvanced::OnEAXRight);
    m_btnEAXRight.AddEvent(
        0, this, (CSWGuiHandler)&CSWGuiOptionsSoundAdvanced::OnEnterOption);
    m_btnEAX.AddEvent(
        0, this, (CSWGuiHandler)&CSWGuiOptionsSoundAdvanced::OnEnterOption);
    SetUpOptions();
    CSWGuiButton* pBack = &m_btnBack;
    pBack->m_bFocusable = 0;
    pBack->AddEvent(GUIEVENT_ACTIVATE, this, (CSWGuiHandler)&CSWGuiPanel::OnBButtonPressed);
    CSWGuiButton* pDefault = &m_btnDefault;
    pDefault->m_bFocusable = 0;
    pDefault->AddEvent(39, this,
                       (CSWGuiHandler)&CSWGuiOptionsSoundAdvanced::OnDefault);
    CSWGuiButton* pCancel = &m_btnCancel;
    pCancel->m_bFocusable = 0;
    pCancel->AddEvent(
        39, this, (CSWGuiHandler)&CSWGuiOptionsSoundAdvanced::OnDiscardChanges);
    SetActiveControl(&m_cbForceSoftware, FALSE);
    m_bDiscard = FALSE;
}
// PC 0x006E2600
CSWGuiOptionsMouse::CSWGuiOptionsMouse(CSWGuiManager* pManager)
    : CSWGuiPanel(pManager)
{
    StartLoadFromLayout("optmouse");
    InitControl(m_sldMouseSen, "SLI_MOUSESEN", TRUE);
    InitControl(m_lblMouseSen, "LBL_MOUSESEN", TRUE);
    InitControl(m_cbRevButtons, "CB_REVBUTTONS", TRUE);
    InitControl(m_lblTitle, "LBL_TITLE", TRUE);
    InitControl(m_lbDescription, "LB_DESC", TRUE);
    InitControl(m_btnBack, "BTN_BACK", TRUE);
    InitControl(m_btnDefault, "BTN_DEFAULT", TRUE);
    m_lbDescription.m_nSelectSound = CSWGuiManager::GUISOUND_SELECTION;
    StopLoadFromLayout();
    CSWGuiLabel* pProtoLabel = (CSWGuiLabel*)m_lbDescription.m_pProtoItem;
    m_lblDescription.Initialize(pProtoLabel->m_cExtent, pProtoLabel, 1.0f);
    m_cbRevButtons.AddEvent(
        39, this, (CSWGuiHandler)&CSWGuiOptionsMouse::OnRevMouseButtons);
    m_cbRevButtons.AddEvent(
        45, this, (CSWGuiHandler)&CSWGuiOptionsMouse::OnRevMouseButtons);
    m_cbRevButtons.AddEvent(
        0, this, (CSWGuiHandler)&CSWGuiOptionsMouse::OnEnterRevMouseButtons);
    m_sldMouseSen.AddEvent(
        39, this, (CSWGuiHandler)&CSWGuiOptionsMouse::OnMoveMouseSenSlider);
    m_sldMouseSen.AddEvent(0, this,
                           (CSWGuiHandler)&CSWGuiOptionsMouse::OnEnterSlider);
    m_sldMouseSen.AddEvent(1, this,
                           (CSWGuiHandler)&CSWGuiOptionsSound::OnExitSlider);
    m_sldMouseSen.AddEvent(
        47, this, (CSWGuiHandler)&CSWGuiOptionsMouse::OnMoveMouseSenSlider);
    m_sldMouseSen.AddEvent(
        48, this, (CSWGuiHandler)&CSWGuiOptionsMouse::OnMoveMouseSenSlider);
    m_sldMouseSen.AddEvent(
        63, this, (CSWGuiHandler)&CSWGuiOptionsMouse::OnMoveMouseSenSlider);
    m_sldMouseSen.AddEvent(
        64, this, (CSWGuiHandler)&CSWGuiOptionsMouse::OnMoveMouseSenSlider);
    m_sldMouseSen.m_nIndex = 48013;
    m_lblMouseSen.m_nIndex = 48013;
    m_cbRevButtons.m_nIndex = 48450;
    CSWGuiButton* pBack = &m_btnBack;
    pBack->m_bFocusable = 0;
    pBack->AddEvent(GUIEVENT_ACTIVATE, this, (CSWGuiHandler)&CSWGuiPanel::OnBButtonPressed);
    CSWGuiButton* pDefault = &m_btnDefault;
    pDefault->m_bFocusable = 0;
    pDefault->AddEvent(GUIEVENT_ACTIVATE, this, (CSWGuiHandler)&CSWGuiOptionsMouse::OnDefault);
    SetActiveControl(&m_sldMouseSen, FALSE);
    SetUpOptions();
}
// PC 0x006E0100
void CSWGuiOptionsFeedback::OnDefault(CSWGuiControl* pControl)
{
    if (pControl->m_bSelected != 0)
    {
        CClientOptions* pOptions =
            g_pAppManager->GetClientExoApp()->GetClientOptions();
        pOptions->SetDefaultFeedbackOptions();
        SetUpOptions();
    }
}
// PC 0x006E0130  Xbox 0x00118740
void CSWGuiOptionsFeedback::OnEnterSlot(CSWGuiControl* pControl)
{
#ifdef _XBOX
    int nSlot = -1;
    int i = 0;
    CSWGuiOptionsCheckbox* pButton = m_aCheckboxes;
    do
    {
        if (nSlot != -1)
        {
            break;
        }
        if (pControl == pButton)
        {
            nSlot = i;
        }
        i++;
        pButton++;
    } while (i < 7);
    switch (nSlot)
    {
    case 0:
        SetDescription(42286);
        break;
    case 1:
        SetDescription(42287);
        break;
    case 2:
        SetDescription(42288);
        break;
    case 3:
        SetDescription(42289);
        break;
    case 4:
        SetDescription(42290);
        break;
    case 5:
        SetDescription(42291);
        break;
    case 6:
        SetDescription(42451);
        break;
    }
#else
    SetDescription(pControl->m_nIndex);
#endif
}

#ifndef _XBOX
void CSWGuiOptionsGraphics::OnEnterSlot(CSWGuiControl* pControl)  // PC 0x006E0140
{
    SetDescription(pControl->m_nIndex);
}
// PC 0x006E0150
void CSWGuiOptionsGraphics::OnEnterSlider(CSWGuiControl* pControl)
{
    if (pControl == &m_sldGamma)
    {
        SetDescription(42310);
    }
    CSWGuiImageParams* pParams = &pControl->AsSlider()->m_cImage.m_cParams;
    pParams->m_bPulsing = 1;
}
// PC 0x006E0190
void CSWGuiOptionsGraphics::OnDefault(CSWGuiControl* pControl)
{
    if (pControl->m_bSelected != 0)
    {
        CClientOptions* pOptions =
            g_pAppManager->GetClientExoApp()->GetClientOptions();
        pOptions->SetDefaultGraphicsOptions();
        SetUpOptions();
    }
}
// PC 0x006E01C0
void CSWGuiOptionsGraphicsAdvanced::HandleInputEvent(int nEvent, int nState)
{
    if (nState != 0)
    {
        switch (nEvent)
        {
        case 45:
            m_pManager->PlayGuiSound(CSWGuiManager::GUISOUND_CLICK);
            break;
        case 40:
        case 46:
            if (m_bDiscard)
            {
                m_bDiscard = FALSE;
            }
            else
            {
                SetNewOptions();
                if (m_bChanged)
                {
                    CExoIni cIni;
                    CExoString sValue;
                    {
                        BOOL bRead = cIni.ReadIniEntry(
                            sValue, ".\\swkotor.ini", "Graphics Options",
                            "Disable Vertex Buffer Objects");
                        if (bRead && sValue.AsINT() == 1)
                        {
                            AurDisableVertexBufferObjects();
                        }
                    }
                    CClientExoApp* pApp = g_pAppManager->GetClientExoApp();
                    pApp->GetClientOptions()->SetAntiAlias(m_nAntiAlias);
                    ReInitAurora(g_nScreenWidth, g_nScreenHeight,
                                 g_nBitsPerPixel, g_pAurora->FullScreen(), TRUE);
                    {
                        BOOL bRead = cIni.ReadIniEntry(sValue, ".\\swkotor.ini",
                                                      "Graphics Options",
                                                      "Disable Write-Only VBO");
                        if (bRead)
                        {
                            if (sValue.AsINT() == 1)
                            {
                                AurDisableVertexBufferObjectsWriteOnly();
                            }
                            else
                            {
                                AurEnableVertexBufferObjectsWriteOnly();
                            }
                        }
                    }
                    m_bChanged = FALSE;
                }
            }
            m_bChanged = FALSE;
            m_pManager->PlayGuiSound(CSWGuiManager::GUISOUND_CLICK);
            m_pManager->PopModalPanel();
            m_bDeferredRemoval = 0;
            m_nExitState = EXITSTATE_DELETE;
            m_pGraphics->SetUpOptions();
            break;
        }
    }
    return CSWGuiPanel::HandleInputEvent(nEvent, nState);
}
// PC 0x006E0460
void CSWGuiOptionsGraphicsAdvanced::OnEnterSlot(CSWGuiControl* pControl)
{
    SetDescription(pControl->m_nIndex);
}
// PC 0x006E0470
void CSWGuiOptionsGraphicsAdvanced::OnDefault(CSWGuiControl* pControl)
{
    if (pControl->m_bSelected != 0)
    {
        CClientOptions* pOptions =
            g_pAppManager->GetClientExoApp()->GetClientOptions();
        pOptions->SetDefaultAdvancedGraphicsOptions();
        SetUpOptions();
    }
}
// PC 0x006E04A0
void CSWGuiOptionsGraphicsAdvanced::OnTexQualLeft(CSWGuiControl* pControl)
{
    if (pControl->m_bSelected != 0)
    {
        if (m_nTexQual > 0)
        {
            m_nTexQual--;
            SetTexQualText();
            m_pManager->PlayGuiSound(CSWGuiManager::GUISOUND_SELECTION);
        }
    }
}
// PC 0x006E04E0
void CSWGuiOptionsGraphicsAdvanced::OnTexQualRight(CSWGuiControl* pControl)
{
    if (pControl->m_bSelected != 0)
    {
        if (m_nTexQual <= m_nMaxTexQual)
        {
            m_nTexQual++;
            SetTexQualText();
            m_pManager->PlayGuiSound(CSWGuiManager::GUISOUND_SELECTION);
        }
    }
}
// PC 0x006E0520
void CSWGuiOptionsGraphicsAdvanced::OnAntiAliasLeft(CSWGuiControl* pControl)
{
    if (pControl->m_bSelected != 0)
    {
        if (m_nAntiAlias > 0)
        {
            BOOL bFound = FALSE;
            if (m_nAntiAlias >= 8)
            {
                m_nAntiAlias = 6;
                if (AurQueryAntiAliasingMode(6) != 0)
                {
                    bFound = TRUE;
                }
            }
            if (m_nAntiAlias >= 6 && !bFound)
            {
                m_nAntiAlias = 4;
                if (AurQueryAntiAliasingMode(4) != 0)
                {
                    bFound = TRUE;
                }
            }
            if (m_nAntiAlias >= 4 && !bFound)
            {
                m_nAntiAlias = 2;
                if (AurQueryAntiAliasingMode(2) != 0)
                {
                    bFound = TRUE;
                }
            }
            if (!bFound)
            {
                m_nAntiAlias = 0;
            }
            SetAntiAliasText();
            m_pManager->PlayGuiSound(CSWGuiManager::GUISOUND_SELECTION);
        }
    }
}
// PC 0x006E05E0
void CSWGuiOptionsGraphicsAdvanced::OnAntiAliasRight(CSWGuiControl* pControl)
{
    if (pControl->m_bSelected != 0)
    {
        if (m_nAntiAlias != 8)
        {
            int nAntiAlias = m_nAntiAlias;
            BOOL bFound = FALSE;
            if (nAntiAlias <= 0)
            {
                nAntiAlias = 2;
                if (AurQueryAntiAliasingMode(nAntiAlias) != 0)
                {
                    bFound = TRUE;
                }
            }
            if (nAntiAlias <= 2 && !bFound)
            {
                nAntiAlias = 4;
                if (AurQueryAntiAliasingMode(nAntiAlias) != 0)
                {
                    bFound = TRUE;
                }
            }
            if (nAntiAlias <= 4 && !bFound)
            {
                nAntiAlias = 6;
                if (AurQueryAntiAliasingMode(nAntiAlias) != 0)
                {
                    bFound = TRUE;
                }
            }
            if (nAntiAlias <= 6 && !bFound)
            {
                nAntiAlias = 8;
                if (AurQueryAntiAliasingMode(nAntiAlias) != 0)
                {
                    bFound = TRUE;
                }
            }
            if (bFound)
            {
                m_nAntiAlias = nAntiAlias;
            }
            SetAntiAliasText();
            m_pManager->PlayGuiSound(CSWGuiManager::GUISOUND_SELECTION);
        }
    }
}
// PC 0x006E0680
void CSWGuiOptionsGraphicsAdvanced::OnAnisotropyLeft(CSWGuiControl* pControl)
{
    if (pControl->m_bSelected != 0)
    {
        if (m_nAnisotropy > 0)
        {
            int nAnisotropy = m_nAnisotropy / 2;
            m_nAnisotropy = nAnisotropy;
            if (nAnisotropy <= 0)
            {
                m_nAnisotropy = 1;
            }
            SetAnisotropyText();
            m_pManager->PlayGuiSound(CSWGuiManager::GUISOUND_SELECTION);
        }
    }
}
// PC 0x006E06D0
void CSWGuiOptionsGraphicsAdvanced::OnAnisotropyRight(CSWGuiControl* pControl)
{
    if (pControl->m_bSelected != 0)
    {
        int nAnisotropy = m_nAnisotropy;
        if (nAnisotropy < AurQueryMaximumAnisotropy())
        {
            m_nAnisotropy = 2 * nAnisotropy;
            SetAnisotropyText();
            m_pManager->PlayGuiSound(CSWGuiManager::GUISOUND_SELECTION);
        }
    }
}
#endif
// PC 0x006E2DF0  Xbox 0x00119B40
void CSWGuiOptionsMain::OnFeedbackOpt(CSWGuiControl* pControl)
{
    int bSelected = pControl->m_bSelected;
    if (bSelected != FALSE)
    {
        CSWGuiOptionsFeedback* pPanel = new CSWGuiOptionsFeedback(GetManager());
        m_pManager->AddPanel(pPanel, CSWGuiManager::PANEL_MODE_MODAL, TRUE);
    }
}

#ifndef _XBOX
// Dead code: not in the PC executable
void CSWGuiOptionsFeedback::SetActiveButton(int nOption)
{
    if (nOption >= 0 && nOption < OPTION_COUNT)
    {
        m_lbOptions.SetActiveControl(m_lbOptions.GetControl(nOption), FALSE);
    }
}
#endif

#ifndef _XBOX
CSWGuiOptionsGraphics::CSWGuiOptionsGraphics(CSWGuiManager* pManager)  // PC 0x006E2E70
    : CSWGuiPanel(pManager)
{
    StartLoadFromLayout("optgraphics");
    InitControl(m_sldGamma, "SLI_GAMMA", TRUE);
    InitControl(m_lblTitle, "LBL_TITLE", TRUE);
    InitControl(m_lbDescription, "LB_DESC", TRUE);
    InitControl(m_lblGamma, "LBL_GAMMA", TRUE);
    InitControl(m_btnResolution, "BTN_RESOLUTION", TRUE);
    InitControl(m_btnResolutionLeft, "BTN_RESOLUTIONLEFT", TRUE);
    InitControl(m_btnResolutionRight, "BTN_RESOLUTIONRIGHT", TRUE);
    InitControl(m_cbShadows, "CB_SHADOWS", TRUE);
    InitControl(m_cbGrass, "CB_GRASS", TRUE);
    InitControl(m_btnAdvanced, "BTN_ADVANCED", TRUE);
    m_sldGamma.m_nIndex = 42310;
    m_lblGamma.m_nIndex = 42310;
    m_btnResolution.m_nIndex = 47967;
    m_btnResolutionLeft.m_nIndex = 47967;
    m_btnResolutionRight.m_nIndex = 47967;
    m_cbShadows.m_nIndex = 47951;
    m_cbGrass.m_nIndex = 47955;
    m_btnAdvanced.m_nIndex = 49070;
    m_lbDescription.m_nSelectSound = CSWGuiManager::GUISOUND_SELECTION;
    InitControl(m_btnBack, "BTN_BACK", TRUE);
    InitControl(m_btnDefault, "BTN_DEFAULT", TRUE);
    StopLoadFromLayout();
    CSWGuiLabel* pProtoLabel = (CSWGuiLabel*)m_lbDescription.m_pProtoItem;
    m_lblDescription.Initialize(pProtoLabel->m_cExtent, pProtoLabel, 1.0f);
    m_sldGamma.SetCurValue(57);
    m_sldGamma.AddEvent(0, this,
                        (CSWGuiHandler)&CSWGuiOptionsGraphics::OnEnterSlider);
    m_sldGamma.AddEvent(1, this,
                        (CSWGuiHandler)&CSWGuiOptionsSound::OnExitSlider);
    m_sldGamma.AddEvent(
        47, this, (CSWGuiHandler)&CSWGuiOptionsGraphics::OnMoveGammaSlider);
    m_sldGamma.AddEvent(
        48, this, (CSWGuiHandler)&CSWGuiOptionsGraphics::OnMoveGammaSlider);
    m_sldGamma.AddEvent(
        63, this, (CSWGuiHandler)&CSWGuiOptionsGraphics::OnMoveGammaSlider);
    m_sldGamma.AddEvent(
        64, this, (CSWGuiHandler)&CSWGuiOptionsGraphics::OnMoveGammaSlider);
    m_sldGamma.AddEvent(42, this,
                        (CSWGuiHandler)&CSWGuiOptionsGraphics::OnDefault);
    m_sldGamma.AddEvent(
        39, this, (CSWGuiHandler)&CSWGuiOptionsGraphics::OnMoveGammaSlider);
    m_btnResolution.AddEvent(
        0, this, (CSWGuiHandler)&CSWGuiOptionsGraphics::OnEnterSlot);
    m_cbShadows.AddEvent(0, this,
                         (CSWGuiHandler)&CSWGuiOptionsGraphics::OnEnterSlot);
    m_cbGrass.AddEvent(0, this,
                       (CSWGuiHandler)&CSWGuiOptionsGraphics::OnEnterSlot);
    m_btnResolution.AddEvent(
        39, this, (CSWGuiHandler)&CSWGuiOptionsGraphics::OnResolution);
    m_cbShadows.AddEvent(39, this,
                         (CSWGuiHandler)&CSWGuiOptionsGraphics::OnShadows);
    m_cbGrass.AddEvent(39, this,
                       (CSWGuiHandler)&CSWGuiOptionsGraphics::OnGrass);
    SetUpOptions();
    CSWGuiButton* pBack = &m_btnBack;
    pBack->m_bFocusable = 0;
    pBack->AddEvent(GUIEVENT_ACTIVATE, this, (CSWGuiHandler)&CSWGuiPanel::OnBButtonPressed);
    CSWGuiButton* pDefault = &m_btnDefault;
    pDefault->m_bFocusable = 0;
    pDefault->AddEvent(39, this,
                       (CSWGuiHandler)&CSWGuiOptionsGraphics::OnDefault);
    CSWGuiButton* pAdvanced = &m_btnAdvanced;
    pAdvanced->m_bFocusable = 0;
    pAdvanced->AddEvent(39, this,
                        (CSWGuiHandler)&CSWGuiOptionsGraphics::OnAdvanced);
    SetActiveControl(&m_sldGamma, FALSE);
    m_bReInitPending = FALSE;
}
#endif
// PC 0x006E3550  Xbox 0x001188B0
CSWGuiOptionsSound::CSWGuiOptionsSound(CSWGuiManager* pManager)
    : CSWGuiPanel(pManager)
{
#ifdef _XBOX
    StartLoadFromLayout("optgraphics");
    InitControl(m_sldGamma, "SLI_GAMMA", TRUE);
    InitControl(m_sldMusic, "SLI_MUSIC", TRUE);
    InitControl(m_sldVoice, "SLI_VO", TRUE);
    InitControl(m_sldEffects, "SLI_FX", TRUE);
    InitControl(m_sldMovie, "SLI_MOVIE", TRUE);
    InitControl(m_lblGamma, "LBL_GAMMA", TRUE);
    InitControl(m_lblMusic, "LBL_MUSIC", TRUE);
    InitControl(m_lblVoice, "LBL_VO", TRUE);
    InitControl(m_lblEffects, "LBL_FX", TRUE);
    InitControl(m_lblMovie, "LBL_MOVIE", TRUE);
    InitControl(m_lblB, "LBL_B", TRUE);
    InitControl(m_lblBack, "LBL_BACK", TRUE);
    InitControl(m_lblTitle, "LBL_TITLE", TRUE);
    InitControl(m_lblY, "LBL_Y", TRUE);
    InitControl(m_lblDefault, "LBL_DEFAULT", TRUE);
    InitControl(m_lblRAnalog, "LBL_RANALOG", TRUE);
    InitControl(m_lbDescription, "LB_DESC", TRUE);
    m_lbDescription.m_nSelectSound = CSWGuiManager::GUISOUND_SELECTION;
    StopLoadFromLayout();
    CSWGuiLabel* pProtoLabel = (CSWGuiLabel*)m_lbDescription.m_pProtoItem;
    m_lblDescription.Initialize(pProtoLabel->m_cExtent, pProtoLabel, 1.0f);
    m_sldGamma.SetCurValue(50);
    m_sldMusic.SetCurValue(50);
    m_sldVoice.SetCurValue(50);
    m_sldEffects.SetCurValue(50);
    m_sldMovie.SetCurValue(50);
    m_sldGamma.AddEvent(0, this,
                        (CSWGuiHandler)&CSWGuiOptionsSound::OnEnterSlider);
    m_sldMusic.AddEvent(0, this,
                        (CSWGuiHandler)&CSWGuiOptionsSound::OnEnterSlider);
    m_sldVoice.AddEvent(0, this,
                        (CSWGuiHandler)&CSWGuiOptionsSound::OnEnterSlider);
    m_sldEffects.AddEvent(0, this,
                        (CSWGuiHandler)&CSWGuiOptionsSound::OnEnterSlider);
    m_sldMovie.AddEvent(0, this,
                        (CSWGuiHandler)&CSWGuiOptionsSound::OnEnterSlider);
    m_sldGamma.AddEvent(1, this,
                        (CSWGuiHandler)&CSWGuiOptionsSound::OnExitSlider);
    m_sldMusic.AddEvent(1, this,
                        (CSWGuiHandler)&CSWGuiOptionsSound::OnExitSlider);
    m_sldVoice.AddEvent(1, this,
                        (CSWGuiHandler)&CSWGuiOptionsSound::OnExitSlider);
    m_sldEffects.AddEvent(1, this,
                        (CSWGuiHandler)&CSWGuiOptionsSound::OnExitSlider);
    m_sldMovie.AddEvent(1, this,
                        (CSWGuiHandler)&CSWGuiOptionsSound::OnExitSlider);
    m_sldGamma.AddEvent(47, this,
                        (CSWGuiHandler)&CSWGuiOptionsSound::OnMoveGammaSlider);
    m_sldMusic.AddEvent(47, this,
                        (CSWGuiHandler)&CSWGuiOptionsSound::OnMoveVolumeSlider);
    m_sldVoice.AddEvent(47, this,
                        (CSWGuiHandler)&CSWGuiOptionsSound::OnMoveVolumeSlider);
    m_sldEffects.AddEvent(47, this,
                        (CSWGuiHandler)&CSWGuiOptionsSound::OnMoveVolumeSlider);
    m_sldMovie.AddEvent(47, this,
                        (CSWGuiHandler)&CSWGuiOptionsSound::OnMoveVolumeSlider);
    m_sldGamma.AddEvent(48, this,
                        (CSWGuiHandler)&CSWGuiOptionsSound::OnMoveGammaSlider);
    m_sldMusic.AddEvent(48, this,
                        (CSWGuiHandler)&CSWGuiOptionsSound::OnMoveVolumeSlider);
    m_sldVoice.AddEvent(48, this,
                        (CSWGuiHandler)&CSWGuiOptionsSound::OnMoveVolumeSlider);
    m_sldEffects.AddEvent(48, this,
                        (CSWGuiHandler)&CSWGuiOptionsSound::OnMoveVolumeSlider);
    m_sldMovie.AddEvent(48, this,
                        (CSWGuiHandler)&CSWGuiOptionsSound::OnMoveVolumeSlider);
    m_sldGamma.AddEvent(63, this,
                        (CSWGuiHandler)&CSWGuiOptionsSound::OnMoveGammaSlider);
    m_sldMusic.AddEvent(63, this,
                        (CSWGuiHandler)&CSWGuiOptionsSound::OnMoveVolumeSlider);
    m_sldVoice.AddEvent(63, this,
                        (CSWGuiHandler)&CSWGuiOptionsSound::OnMoveVolumeSlider);
    m_sldEffects.AddEvent(63, this,
                        (CSWGuiHandler)&CSWGuiOptionsSound::OnMoveVolumeSlider);
    m_sldMovie.AddEvent(63, this,
                        (CSWGuiHandler)&CSWGuiOptionsSound::OnMoveVolumeSlider);
    m_sldGamma.AddEvent(64, this,
                        (CSWGuiHandler)&CSWGuiOptionsSound::OnMoveGammaSlider);
    m_sldMusic.AddEvent(64, this,
                        (CSWGuiHandler)&CSWGuiOptionsSound::OnMoveVolumeSlider);
    m_sldVoice.AddEvent(64, this,
                        (CSWGuiHandler)&CSWGuiOptionsSound::OnMoveVolumeSlider);
    m_sldEffects.AddEvent(64, this,
                        (CSWGuiHandler)&CSWGuiOptionsSound::OnMoveVolumeSlider);
    m_sldMovie.AddEvent(64, this,
                        (CSWGuiHandler)&CSWGuiOptionsSound::OnMoveVolumeSlider);
    m_sldGamma.AddEvent(42, this,
                        (CSWGuiHandler)&CSWGuiOptionsSound::OnDefault);
    m_sldMusic.AddEvent(42, this,
                        (CSWGuiHandler)&CSWGuiOptionsSound::OnDefault);
    m_sldVoice.AddEvent(42, this,
                        (CSWGuiHandler)&CSWGuiOptionsSound::OnDefault);
    m_sldEffects.AddEvent(42, this,
                        (CSWGuiHandler)&CSWGuiOptionsSound::OnDefault);
    m_sldMovie.AddEvent(42, this,
                        (CSWGuiHandler)&CSWGuiOptionsSound::OnDefault);
    m_sldGamma.SetCurValue(
        g_pAppManager->GetClientExoApp()->GetClientOptions()->m_nBrightness);
    m_sldMusic.SetCurValue(
        g_pAppManager->GetClientExoApp()->GetClientOptions()->m_nMusicVolume);
    m_sldVoice.SetCurValue(
        g_pAppManager->GetClientExoApp()->GetClientOptions()->m_nVoiceVolume);
    m_sldEffects.SetCurValue(
        g_pAppManager->GetClientExoApp()->GetClientOptions()->m_nSoundEffectsVolume);
    m_sldMovie.SetCurValue(
        g_pAppManager->GetClientExoApp()->GetClientOptions()->m_nMovieVolume);
    OnMoveGammaSlider(&m_sldGamma);
    OnMoveVolumeSlider(&m_sldMusic);
    OnMoveVolumeSlider(&m_sldVoice);
    OnMoveVolumeSlider(&m_sldEffects);
    OnMoveVolumeSlider(&m_sldMovie);
    SetActiveControl(&m_sldGamma, FALSE);
#else
    StartLoadFromLayout("optsound");
    InitControl(m_sldMusic, "SLI_MUSIC", TRUE);
    InitControl(m_sldVoice, "SLI_VO", TRUE);
    InitControl(m_sldEffects, "SLI_FX", TRUE);
    InitControl(m_sldMovie, "SLI_MOVIE", TRUE);
    InitControl(m_lblMusic, "LBL_MUSIC", TRUE);
    InitControl(m_lblVoice, "LBL_VO", TRUE);
    InitControl(m_lblEffects, "LBL_FX", TRUE);
    InitControl(m_lblMovie, "LBL_MOVIE", TRUE);
    InitControl(m_btnAdvanced, "BTN_ADVANCED", TRUE);
    InitControl(m_lblTitle, "LBL_TITLE", TRUE);
    InitControl(m_lbDescription, "LB_DESC", TRUE);
    m_sldMusic.m_nIndex = 42311;
    m_sldVoice.m_nIndex = 42312;
    m_sldEffects.m_nIndex = 42313;
    m_sldMovie.m_nIndex = 47921;
    m_btnAdvanced.m_nIndex = 49073;
    m_lbDescription.m_nSelectSound = CSWGuiManager::GUISOUND_SELECTION;
    InitControl(m_btnBack, "BTN_BACK", TRUE);
    InitControl(m_btnDefault, "BTN_DEFAULT", TRUE);
    StopLoadFromLayout();
    CSWGuiLabel* pProtoLabel = (CSWGuiLabel*)m_lbDescription.m_pProtoItem;
    m_lblDescription.Initialize(pProtoLabel->m_cExtent, pProtoLabel, 1.0f);
    m_sldMusic.SetCurValue(50);
    m_sldVoice.SetCurValue(50);
    m_sldEffects.SetCurValue(50);
    m_sldMovie.SetCurValue(50);
    m_sldMusic.AddEvent(0, this,
                        (CSWGuiHandler)&CSWGuiOptionsSound::OnEnterSlider);
    m_sldVoice.AddEvent(0, this,
                        (CSWGuiHandler)&CSWGuiOptionsSound::OnEnterSlider);
    m_sldEffects.AddEvent(0, this,
                          (CSWGuiHandler)&CSWGuiOptionsSound::OnEnterSlider);
    m_sldMovie.AddEvent(0, this,
                        (CSWGuiHandler)&CSWGuiOptionsSound::OnEnterSlider);
    m_sldMusic.AddEvent(1, this,
                        (CSWGuiHandler)&CSWGuiOptionsSound::OnExitSlider);
    m_sldVoice.AddEvent(1, this,
                        (CSWGuiHandler)&CSWGuiOptionsSound::OnExitSlider);
    m_sldEffects.AddEvent(1, this,
                          (CSWGuiHandler)&CSWGuiOptionsSound::OnExitSlider);
    m_sldMovie.AddEvent(1, this,
                        (CSWGuiHandler)&CSWGuiOptionsSound::OnExitSlider);
    m_sldMusic.AddEvent(47, this,
                        (CSWGuiHandler)&CSWGuiOptionsSound::OnMoveVolumeSlider);
    m_sldVoice.AddEvent(47, this,
                        (CSWGuiHandler)&CSWGuiOptionsSound::OnMoveVolumeSlider);
    m_sldEffects.AddEvent(
        47, this, (CSWGuiHandler)&CSWGuiOptionsSound::OnMoveVolumeSlider);
    m_sldMovie.AddEvent(47, this,
                        (CSWGuiHandler)&CSWGuiOptionsSound::OnMoveVolumeSlider);
    m_sldMusic.AddEvent(48, this,
                        (CSWGuiHandler)&CSWGuiOptionsSound::OnMoveVolumeSlider);
    m_sldVoice.AddEvent(48, this,
                        (CSWGuiHandler)&CSWGuiOptionsSound::OnMoveVolumeSlider);
    m_sldEffects.AddEvent(
        48, this, (CSWGuiHandler)&CSWGuiOptionsSound::OnMoveVolumeSlider);
    m_sldMovie.AddEvent(48, this,
                        (CSWGuiHandler)&CSWGuiOptionsSound::OnMoveVolumeSlider);
    m_sldMusic.AddEvent(63, this,
                        (CSWGuiHandler)&CSWGuiOptionsSound::OnMoveVolumeSlider);
    m_sldVoice.AddEvent(63, this,
                        (CSWGuiHandler)&CSWGuiOptionsSound::OnMoveVolumeSlider);
    m_sldEffects.AddEvent(
        63, this, (CSWGuiHandler)&CSWGuiOptionsSound::OnMoveVolumeSlider);
    m_sldMovie.AddEvent(63, this,
                        (CSWGuiHandler)&CSWGuiOptionsSound::OnMoveVolumeSlider);
    m_sldMusic.AddEvent(64, this,
                        (CSWGuiHandler)&CSWGuiOptionsSound::OnMoveVolumeSlider);
    m_sldVoice.AddEvent(64, this,
                        (CSWGuiHandler)&CSWGuiOptionsSound::OnMoveVolumeSlider);
    m_sldEffects.AddEvent(
        64, this, (CSWGuiHandler)&CSWGuiOptionsSound::OnMoveVolumeSlider);
    m_sldMovie.AddEvent(64, this,
                        (CSWGuiHandler)&CSWGuiOptionsSound::OnMoveVolumeSlider);
    m_sldMusic.AddEvent(42, this,
                        (CSWGuiHandler)&CSWGuiOptionsSound::OnDefault);
    m_sldVoice.AddEvent(42, this,
                        (CSWGuiHandler)&CSWGuiOptionsSound::OnDefault);
    m_sldEffects.AddEvent(42, this,
                          (CSWGuiHandler)&CSWGuiOptionsSound::OnDefault);
    m_sldMovie.AddEvent(42, this,
                        (CSWGuiHandler)&CSWGuiOptionsSound::OnDefault);
    m_sldMusic.AddEvent(39, this,
                        (CSWGuiHandler)&CSWGuiOptionsSound::OnMoveVolumeSlider);
    m_sldVoice.AddEvent(39, this,
                        (CSWGuiHandler)&CSWGuiOptionsSound::OnMoveVolumeSlider);
    m_sldEffects.AddEvent(
        39, this, (CSWGuiHandler)&CSWGuiOptionsSound::OnMoveVolumeSlider);
    m_sldMovie.AddEvent(39, this,
                        (CSWGuiHandler)&CSWGuiOptionsSound::OnMoveVolumeSlider);
    m_btnAdvanced.AddEvent(39, this,
                           (CSWGuiHandler)&CSWGuiOptionsSound::OnAdvanced);
    SetUpOptions();
    CSWGuiButton* pBack = &m_btnBack;
    pBack->m_bFocusable = 0;
    pBack->AddEvent(GUIEVENT_ACTIVATE, this, (CSWGuiHandler)&CSWGuiPanel::OnBButtonPressed);
    CSWGuiButton* pDefault = &m_btnDefault;
    pDefault->m_bFocusable = 0;
    pDefault->AddEvent(GUIEVENT_ACTIVATE, this, (CSWGuiHandler)&CSWGuiOptionsSound::OnDefault);
    SetActiveControl(&m_sldMusic, FALSE);
#endif
}

#ifndef _XBOX
void CSWGuiOptionsMain::OnGraphicsOpt(CSWGuiControl* pControl)  // PC 0x006E3D80
{
    int bSelected = pControl->m_bSelected;
    if (bSelected != FALSE)
    {
        CSWGuiOptionsGraphics* pPanel = new CSWGuiOptionsGraphics(GetManager());
        m_pManager->AddPanel(pPanel, CSWGuiManager::PANEL_MODE_MODAL, TRUE);
    }
}
#endif
// PC 0x006E3E00  Xbox 0x001192B0
void CSWGuiOptionsMain::OnSoundOpt(CSWGuiControl* pControl)
{
    int bSelected = pControl->m_bSelected;
    if (bSelected != FALSE)
    {
        CSWGuiOptionsSound* pPanel = new CSWGuiOptionsSound(GetManager());
        m_pManager->AddPanel(pPanel, CSWGuiManager::PANEL_MODE_MODAL, TRUE);
    }
}

#ifdef _XBOX
// Xbox 0x00117B10
void CSWGuiOptionsMain::OnDownload(CSWGuiControl* pControl)
{
    LAUNCH_DATA cLaunchData;

    g_pAppManager->GetClientExoApp()->BusyWaitMenuMusic();
    memset(&cLaunchData, 0, sizeof(cLaunchData));
    XLaunchNewImage("d:\\downloader.xbe", &cLaunchData);
}
// PC 0x006E3E80  Xbox 0x00119BC0
CSWGuiOptionsMain::CSWGuiOptionsMain(CSWGuiManager* pManager)
    : CSWGuiPanel(pManager)
{
    StartLoadFromLayout("optionsmain");
    InitControl(m_btnOptions[0], "BTN_GAMEPLAY", TRUE);
    InitControl(m_btnOptions[1], "BTN_FEEDBACK", TRUE);
    InitControl(m_btnOptions[2], "BTN_AUTOPAUSE", TRUE);
    InitControl(m_btnOptions[3], "BTN_GRAPHICSSOUND", TRUE);
    InitControl(m_btnOptions[4], "BTN_DOWNLOAD", TRUE);
    InitControl(m_lblA, "LBL_A", TRUE);
    InitControl(m_lblSelect, "LBL_SELECT", TRUE);
    InitControl(m_lblB, "LBL_B", TRUE);
    InitControl(m_lblBack, "LBL_BACK", TRUE);
    InitControl(m_lblTitle, "LBL_TITLE", TRUE);
    InitControl(m_lblRAnalog, "LBL_RANALOG", TRUE);
    InitControl(m_lbDescription, "LB_DESC", TRUE);
    m_lbDescription.m_nSelectSound = CSWGuiManager::GUISOUND_SELECTION;
    StopLoadFromLayout();
    CSWGuiLabel* pProtoLabel = (CSWGuiLabel*)m_lbDescription.m_pProtoItem;
    m_lblDescription.Initialize(pProtoLabel->m_cExtent, pProtoLabel, 1.0f);
    m_btnOptions[0].AddEvent(39, this,
                             (CSWGuiHandler)&CSWGuiOptionsMain::OnGameplayOpt);
    m_btnOptions[1].AddEvent(39, this,
                             (CSWGuiHandler)&CSWGuiOptionsMain::OnFeedbackOpt);
    m_btnOptions[2].AddEvent(39, this,
                             (CSWGuiHandler)&CSWGuiOptionsMain::OnAutopauseOpt);
    m_btnOptions[3].AddEvent(39, this,
                             (CSWGuiHandler)&CSWGuiOptionsMain::OnSoundOpt);
    m_btnOptions[4].AddEvent(39, this,
                             (CSWGuiHandler)&CSWGuiOptionsMain::OnDownload);
    m_btnOptions[0].AddEvent(45, this,
                             (CSWGuiHandler)&CSWGuiOptionsMain::OnGameplayOpt);
    m_btnOptions[1].AddEvent(45, this,
                             (CSWGuiHandler)&CSWGuiOptionsMain::OnFeedbackOpt);
    m_btnOptions[2].AddEvent(45, this,
                             (CSWGuiHandler)&CSWGuiOptionsMain::OnAutopauseOpt);
    m_btnOptions[3].AddEvent(45, this,
                             (CSWGuiHandler)&CSWGuiOptionsMain::OnSoundOpt);
    m_btnOptions[4].AddEvent(45, this,
                             (CSWGuiHandler)&CSWGuiOptionsMain::OnDownload);
    for (int i = 0; i < NUM_OPTIONS; i++)
    {
        m_btnOptions[i].AddEvent(
            0, this, (CSWGuiHandler)&CSWGuiOptionsMain::OnEnterSlot);
        m_btnOptions[i].m_cBorder.m_cParams.m_vColor = CGuiInGame::COLOR_BLUE;
        m_btnOptions[i].m_cHilite.m_cParams.m_vColor = CGuiInGame::COLOR_YELLOW;
        m_btnOptions[i].m_cHilite.m_cParams.SetPulsingAlpha(TRUE, 1, 0);
    }
    CSWGuiPanel* pPanel = this; pPanel->SetActiveControl(&m_btnOptions[0], FALSE);
}
#else
CSWGuiOptionsMain::CSWGuiOptionsMain(CSWGuiManager* pManager)  // PC 0x006E3E80  Xbox 0x00119BC0
    : CSWGuiPanel(pManager)
{
#ifdef _XBOX
    StartLoadFromLayout("optionsmain");
    InitControl(m_btnOptions[0], "BTN_GAMEPLAY", TRUE);
    InitControl(m_btnOptions[1], "BTN_FEEDBACK", TRUE);
    InitControl(m_btnOptions[2], "BTN_AUTOPAUSE", TRUE);
    InitControl(m_btnOptions[3], "BTN_GRAPHICSSOUND", TRUE);
    InitControl(m_btnOptions[4], "BTN_DOWNLOAD", TRUE);
    InitControl(m_lblA, "LBL_A", TRUE);
    InitControl(m_lblSelect, "LBL_SELECT", TRUE);
    InitControl(m_lblB, "LBL_B", TRUE);
    InitControl(m_lblBack, "LBL_BACK", TRUE);
    InitControl(m_lblTitle, "LBL_TITLE", TRUE);
    InitControl(m_lblRAnalog, "LBL_RANALOG", TRUE);
    InitControl(m_lbDescription, "LB_DESC", TRUE);
    m_lbDescription.m_nSelectSound = CSWGuiManager::GUISOUND_SELECTION;
    StopLoadFromLayout();
    CSWGuiLabel* pProtoLabel = (CSWGuiLabel*)m_lbDescription.m_pProtoItem;
    m_lblDescription.Initialize(pProtoLabel->m_cExtent, pProtoLabel, 1.0f);
    m_btnOptions[0].AddEvent(39, this,
                             (CSWGuiHandler)&CSWGuiOptionsMain::OnGameplayOpt);
    m_btnOptions[1].AddEvent(39, this,
                             (CSWGuiHandler)&CSWGuiOptionsMain::OnFeedbackOpt);
    m_btnOptions[2].AddEvent(39, this,
                             (CSWGuiHandler)&CSWGuiOptionsMain::OnAutopauseOpt);
    m_btnOptions[3].AddEvent(39, this,
                             (CSWGuiHandler)&CSWGuiOptionsMain::OnSoundOpt);
    m_btnOptions[4].AddEvent(39, this,
                             (CSWGuiHandler)&CSWGuiOptionsMain::OnDownloadOpt);
    m_btnOptions[0].AddEvent(45, this,
                             (CSWGuiHandler)&CSWGuiOptionsMain::OnGameplayOpt);
    m_btnOptions[1].AddEvent(45, this,
                             (CSWGuiHandler)&CSWGuiOptionsMain::OnFeedbackOpt);
    m_btnOptions[2].AddEvent(45, this,
                             (CSWGuiHandler)&CSWGuiOptionsMain::OnAutopauseOpt);
    m_btnOptions[3].AddEvent(45, this,
                             (CSWGuiHandler)&CSWGuiOptionsMain::OnSoundOpt);
    m_btnOptions[4].AddEvent(45, this,
                             (CSWGuiHandler)&CSWGuiOptionsMain::OnDownloadOpt);
    for (int i = 0; i < 5; i++)
    {
        m_btnOptions[i].AddEvent(
            0, this, (CSWGuiHandler)&CSWGuiOptionsMain::OnEnterSlot);
        m_btnOptions[i].m_cBorder.m_cParams.m_vColor = CGuiInGame::COLOR_BLUE;
        m_btnOptions[i].m_cHilite.m_cParams.m_vColor = CGuiInGame::COLOR_YELLOW;
        m_btnOptions[i].m_cHilite.m_cParams.SetPulsingAlpha(TRUE, 1, 0);
    }
    CSWGuiPanel* pPanel = this;
    pPanel->SetActiveControl(&m_btnOptions[0], FALSE);
#else
    StartLoadFromLayout("optionsmain");
    InitControl(m_lblTitle, "LBL_TITLE", TRUE);
    InitControl(m_lbDescription, "LB_DESC", TRUE);
    InitControl(m_btnOptions[0], "BTN_GAMEPLAY", TRUE);
    InitControl(m_btnOptions[1], "BTN_FEEDBACK", TRUE);
    InitControl(m_btnOptions[2], "BTN_AUTOPAUSE", TRUE);
    InitControl(m_btnOptions[3], "BTN_GRAPHICS", TRUE);
    InitControl(m_btnOptions[4], "BTN_SOUND", TRUE);
    m_btnOptions[0].m_nIndex = 48006;
    m_btnOptions[1].m_nIndex = 48537;
    m_btnOptions[2].m_nIndex = 48572;
    m_btnOptions[3].m_nIndex = 48010;
    m_btnOptions[4].m_nIndex = 48012;
    InitControl(m_btnBack, "BTN_BACK", TRUE);
    CSWGuiExtent cExtent;
    for (int i = 0; i < 6; i++)
    {
        cExtent = m_btnOptions[i].m_cExtent;
        cExtent.m_nTop += 20;
        m_btnOptions[i].SetExtent(cExtent);
    }
    m_lbDescription.m_nSelectSound = CSWGuiManager::GUISOUND_SELECTION;
    StopLoadFromLayout();
    CSWGuiButton* pBack = &m_btnBack;
    pBack->AddEvent(GUIEVENT_ACTIVATE, this, (CSWGuiHandler)&CSWGuiPanel::OnBButtonPressed);
    pBack->m_bFocusable = 0;
    CSWGuiLabel* pProtoLabel = (CSWGuiLabel*)m_lbDescription.m_pProtoItem;
    m_lblDescription.Initialize(pProtoLabel->m_cExtent, pProtoLabel, 1.0f);
    m_btnOptions[0].AddEvent(39, this,
                             (CSWGuiHandler)&CSWGuiOptionsMain::OnGameplayOpt);
    m_btnOptions[1].AddEvent(39, this,
                             (CSWGuiHandler)&CSWGuiOptionsMain::OnFeedbackOpt);
    m_btnOptions[2].AddEvent(39, this,
                             (CSWGuiHandler)&CSWGuiOptionsMain::OnAutopauseOpt);
    m_btnOptions[3].AddEvent(39, this,
                             (CSWGuiHandler)&CSWGuiOptionsMain::OnGraphicsOpt);
    m_btnOptions[4].AddEvent(39, this,
                             (CSWGuiHandler)&CSWGuiOptionsMain::OnSoundOpt);
    m_btnOptions[0].AddEvent(45, this,
                             (CSWGuiHandler)&CSWGuiOptionsMain::OnGameplayOpt);
    m_btnOptions[1].AddEvent(45, this,
                             (CSWGuiHandler)&CSWGuiOptionsMain::OnFeedbackOpt);
    m_btnOptions[2].AddEvent(45, this,
                             (CSWGuiHandler)&CSWGuiOptionsMain::OnAutopauseOpt);
    m_btnOptions[3].AddEvent(45, this,
                             (CSWGuiHandler)&CSWGuiOptionsMain::OnGraphicsOpt);
    m_btnOptions[4].AddEvent(45, this,
                             (CSWGuiHandler)&CSWGuiOptionsMain::OnSoundOpt);
    for (int i = 0; i < 6; i++)
    {
        m_btnOptions[i].AddEvent(
            0, this, (CSWGuiHandler)&CSWGuiOptionsMain::OnEnterSlot);
        m_btnOptions[i].m_cHilite.m_cParams.SetPulsingAlpha(TRUE, 1, 0);
    }
    CSWGuiPanel* pPanel = this;
    pPanel->SetActiveControl(&m_btnOptions[0], FALSE);
#endif
}
#endif
// PC 0x006E6180
void CSWGuiOptionsMouse::HandleInputEvent(int nEvent, int nState)
{
    if (nState != 0)
    {
        switch (nEvent)
        {
        case 40:
        case 46:
            m_pManager->PlayGuiSound(CSWGuiManager::GUISOUND_CLICK);
            m_pManager->PopModalPanel();
            m_bDeferredRemoval = 0;
            m_nExitState = EXITSTATE_DELETE;
            break;
        case 45:
            if (m_pActiveControl != NULL &&
                m_pActiveControl->AsButtonToggle() != NULL)
            {
                m_pManager->PlayGuiSound(3);
                CSWGuiButtonToggle* pToggle =
                    m_pActiveControl->AsButtonToggle();
                m_pActiveControl->AsButtonToggle()->SetSelected(
                    !pToggle->m_bIsSelected);
            }
            break;
        case 57:
            m_lbDescription.HandleInputEvent(GUIEVENT_UP, 1);
            break;
        case 58:
            m_lbDescription.HandleInputEvent(GUIEVENT_DOWN, 1);
            break;
        }
    }
    return CSWGuiPanel::HandleInputEvent(nEvent, nState);
}

#ifdef _XBOX
// Xbox 0x00117E00
void CSWGuiOptionsFeedback::OnRumble(CSWGuiControl* pControl)
{
    if (pControl->m_bSelected != 0)
    {
        BOOL bRumble = (g_pAppManager->GetClientExoApp()->GetClientOptions()
                           ->m_bFloatingNumbers == 0);
        CClientOptions* pOptions =
            g_pAppManager->GetClientExoApp()->GetClientOptions();
        pOptions->m_bFloatingNumbers = bRumble;
    }
}
// Xbox 0x001180A0
void CSWGuiOptionsSound::OnMoveGammaSlider(CSWGuiControl* pControl)
{
    int nValue = pControl->AsSlider()->m_nCurValue;
    g_pAppManager->GetClientExoApp()->GetClientOptions()->m_nBrightness = nValue;
    g_pAurora->ResetGammaRamp(
        g_pAppManager->GetClientExoApp()->GetClientOptions()->GetGammaSetting(), FALSE);
}
#endif

#include "exobase.h"
#include "appmanager.h"
#include "clientexoapp.h"
#include "clientoptions.h"
#include "nwclass.h"
#include "twodimarrays.h"
#include "twodimarray.h"
#include "guiingame.h"
#include "swguiingamegameplay.h"
#include "swguiinOPTKeyMapping.h"
#include "nwrules.h"
// PC 0x006E6170
void CSWGuiInGameGameplay::OnPanelAdded()
{
    CSWGuiPanel::OnPanelAdded();
}
// PC 0x006E6180  Xbox 0x0011F430
void CSWGuiInGameGameplay::HandleInputEvent(int nEvent, int nState)
{
    if (nState != 0)
    {
        switch (nEvent)
        {
        case GUIEVENT_B_BUTTON:
        case GUIEVENT_BACK_BUTTON:
            m_pManager->PlayGuiSound(CSWGuiManager::GUISOUND_CLICKED_DEFAULT);
            m_pManager->PopModalPanel();
            m_bDeferredRemoval = 0;
            m_nExitState = EXITSTATE_DELETE;
            break;
        case GUIEVENT_START_BUTTON:
            if (m_pActiveControl != NULL &&
                m_pActiveControl->AsButtonToggle() != NULL)
            {
                m_pManager->PlayGuiSound(CSWGuiManager::GUISOUND_CHECKBOX_CHECK);
                CSWGuiButtonToggle* pToggle =
                    m_pActiveControl->AsButtonToggle();
                m_pActiveControl->AsButtonToggle()->SetSelected(
                    !pToggle->m_bIsSelected);
            }
            break;
#ifndef _XBOX
        case GUIEVENT_RIGHT_STICK_UP:
            m_lbxDescription.HandleInputEvent(GUIEVENT_DPAD_UP, 1);
            break;
        case GUIEVENT_RIGHT_STICK_DOWN:
            m_lbxDescription.HandleInputEvent(GUIEVENT_DPAD_DOWN, 1);
            break;
#endif
        }
    }
    return CSWGuiPanel::HandleInputEvent(nEvent, nState);
}
// PC 0x006E62A0  Xbox 0x0011F580
void CSWGuiInGameGameplay::OnAutoLevelUp(CSWGuiControl* pControl)
{
    if (pControl->m_bSelected)
    {
        BOOL bAutoLevelUp = !g_pAppManager->m_pClientExoApp->GetClientOptions()
                                ->m_bAutoLevelUpNPCs;
        g_pAppManager->m_pClientExoApp->GetClientOptions()->SetAutoLevelUpNPCs(
            bAutoLevelUp);
    }
}
// PC 0x006E62E0  Xbox 0x0011F5C0
void CSWGuiInGameGameplay::OnAutoSave(CSWGuiControl* pControl)
{
    if (pControl->m_bSelected)
    {
        BOOL bAutoSave =
            !g_pAppManager->m_pClientExoApp->GetClientOptions()->m_bAutoSave;
        CClientOptions* pOptions =
            g_pAppManager->m_pClientExoApp->GetClientOptions();
        pOptions->m_bAutoSave = bAutoSave;
    }
}
// PC 0x006E6330  Xbox 0x0011F610
void CSWGuiInGameGameplay::OnInvertCam(CSWGuiControl* pControl)
{
    if (pControl->m_bSelected)
    {
        BOOL bInvertCam =
            !g_pAppManager->m_pClientExoApp->GetClientOptions()->m_bMouseLook;
        CClientOptions* pOptions =
            g_pAppManager->m_pClientExoApp->GetClientOptions();
        pOptions->m_bMouseLook = bInvertCam;
    }
}
// PC 0x006E6380  Xbox 0x0011F660
void CSWGuiInGameGameplay::OnReverse(CSWGuiControl* pControl)
{
    if (pControl->m_bSelected)
    {
        BOOL bReverse = !g_pAppManager->m_pClientExoApp->GetClientOptions()
                            ->m_bReverseMinigameYAxis;
        CClientOptions* pOptions =
            g_pAppManager->m_pClientExoApp->GetClientOptions();
        pOptions->m_bReverseMinigameYAxis = bReverse;
    }
}
// PC 0x006E63D0  Xbox 0x0011F6B0
void CSWGuiInGameGameplay::OnCombatMovement(CSWGuiControl* pControl)
{
    if (pControl->m_bSelected)
    {
        BOOL bCombatMovement =
            !g_pAppManager->m_pClientExoApp->GetClientOptions()
                 ->m_bCombatMovement;
        CClientOptions* pOptions =
            g_pAppManager->m_pClientExoApp->GetClientOptions();
        pOptions->m_bCombatMovement = bCombatMovement;
    }
}
// PC 0x006E6420
void CSWGuiInGameGameplay::OnKeyMap(CSWGuiControl* pControl)
{
#ifndef _XBOX
    BOOL bSelected = pControl->m_bSelected;
    if (bSelected)
    {
        CSWGuiInGameOptKeyMappings* pPanel =
            new CSWGuiInGameOptKeyMappings(GetManager());
        m_pManager->AddPanel(pPanel, SWGUI_PANEL_FLAG_PUSH_MODAL | SWGUI_PANEL_FLAG_MODAL, TRUE);
    }
#endif
}
// PC 0x006E64A0
void CSWGuiInGameGameplay::OnMouse(CSWGuiControl* pControl)
{
    BOOL bSelected = pControl->m_bSelected;
    if (bSelected)
    {
        CSWGuiOptionsMouse* pPanel = new CSWGuiOptionsMouse(GetManager());
        m_pManager->AddPanel(pPanel, SWGUI_PANEL_FLAG_PUSH_MODAL | SWGUI_PANEL_FLAG_MODAL, TRUE);
    }
}
// PC 0x006E6520  Xbox 0x0011F700
void CSWGuiInGameGameplay::SetDifficultyText()
{
    int nNameStrRef;
    BOOL bFound;
    {
        CExoString sColumn("NAME");
        CTwoDimArrays* p2DArrays = g_pRules->m_p2DArrays;
#ifdef _XBOX
        EXOXBOXASSERT(p2DArrays->m_pDifficultyOptions != NULL);
#endif
        C2DA* pDifficulty = p2DArrays->m_pDifficultyOptions;
        bFound = pDifficulty->GetINTEntry(m_nDifficulty, sColumn, &nNameStrRef);
    }
    if (bFound)
    {
        m_btnDifficulty.m_cText.m_cParams.SetStrRef(nNameStrRef);
    }

#ifdef _XBOX
    m_lblDiffLeft.SetVisible(TRUE);
    m_lblDiffRight.SetVisible(TRUE);
    if (m_nDifficulty == 0)
    {
        m_lblDiffLeft.SetVisible(FALSE);
    }
    else
    {
        CTwoDimArrays* p2DArrays = g_pRules->m_p2DArrays;
        EXOXBOXASSERT(p2DArrays->m_pDifficultyOptions != NULL);
        if (m_nDifficulty == p2DArrays->m_pDifficultyOptions->GetNumRows() - 2)
        {
            m_lblDiffRight.SetVisible(FALSE);
        }
    }
#else
    m_btnDiffLeft.SetVisible(TRUE);
    m_btnDiffRight.SetVisible(TRUE);
    if (m_nDifficulty == 0)
    {
        m_btnDiffLeft.SetVisible(FALSE);
    }
    else if (m_nDifficulty ==
             g_pRules->m_p2DArrays->m_pDifficultyOptions->m_nNumRows - 2)
    {
        m_btnDiffRight.SetVisible(FALSE);
    }
#endif
}
// PC 0x006E6620  Xbox 0x0011F810
void CSWGuiInGameGameplay::SetDescription(unsigned long nStrRef)
{
#ifdef _XBOX
    CSWGuiTextParams* pParams = &m_lblDescription.m_cText.m_cParams;
    pParams->SetStrRef(nStrRef);
    CExoString sText(pParams->m_sText);
    CSWGuiListBox* pListBox = &m_lbxDescription;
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
    CExoString sText = m_lblDescription.m_cText.m_cParams.m_sText;
    m_lbxDescription.ClearItems();
    CSWGuiExtent cExtent = m_lblDescription.m_cExtent;
    if (sText.GetLength() > 0)
    {
        cExtent.m_nHeight = m_lblDescription.m_cText.GetIdealHeight();
    }
    else
    {
        cExtent.m_nHeight = m_lblDescription.m_cText.GetFontHeight();
    }
    CSWGuiObject* pLabel = &m_lblDescription;
    pLabel->SetExtent(cExtent);
    CSWGuiControl* pControl = &m_lblDescription;
    m_lbxDescription.AddControls(&pControl, 1, FALSE, FALSE, FALSE);
    m_lbxDescription.SetSelectedControl(&m_lblDescription, FALSE);
#endif
}
// PC 0x006E6710  Xbox 0x0011F950
void CSWGuiInGameGameplay::OnEnterDiff(CSWGuiControl* pControl)
{
    CSWGuiTextParams* pText = &m_btnDifficulty.m_cText.m_cParams;
    pText->SetColor(CGuiInGame::COLOR_YELLOW);
    pText->m_bPulsing = 1;
    SetDifficultyText();
    SetDescription(0xA519);
#ifdef _XBOX
    m_lblSelect.m_cText.m_cParams.SetColor(CGuiInGame::DISABLED_TEXT);
#endif
}
// PC 0x006E6750  Xbox 0x0011F9A0
void CSWGuiInGameGameplay::OnExitDiff(CSWGuiControl* pControl)
{
    CSWGuiTextParams* pText = &m_btnDifficulty.m_cText.m_cParams;
    pText->SetColor(CGuiInGame::COLOR_BLUE);
    pText->m_bPulsing = 0;
#ifdef _XBOX
    m_lblSelect.m_cText.m_cParams.SetColor(CGuiInGame::COLOR_BLUE);
#endif
}
// PC 0x006E6770
void CSWGuiInGameGameplay::SetUpOptions()
{
    CClientOptions* pOptions =
        g_pAppManager->m_pClientExoApp->GetClientOptions();
    if (pOptions != NULL)
    {
        CSWGuiButtonToggle* pToggle;
        BOOL bValue;
        m_nDifficulty = pOptions->m_nDifficultyLevel;
        SetDifficultyText();
        bValue = pOptions->m_bAutoLevelUpNPCs;
        pToggle = m_cbAutoLevelUp.AsButtonToggle();
        pToggle->m_bIsSelected = bValue;
        bValue = (pOptions->m_bMouseLook != 0);
        pToggle = m_cbInvertCam.AsButtonToggle();
        pToggle->m_bIsSelected = bValue;
        bValue = (pOptions->m_bAutoSave != 0);
        pToggle = m_cbAutoSave.AsButtonToggle();
        pToggle->m_bIsSelected = bValue;
        bValue = (pOptions->m_bReverseMinigameYAxis != 0);
        pToggle = m_cbReverse.AsButtonToggle();
        pToggle->m_bIsSelected = bValue;
        bValue = (pOptions->m_bCombatMovement != 0);
        pToggle = m_cbCombatMovement.AsButtonToggle();
        pToggle->m_bIsSelected = bValue;
    }
}
// PC 0x006E68A0  Xbox 0x0011F9D0
void CSWGuiInGameGameplay::OnEnterSlot(CSWGuiControl* pControl)
{
    SetDescription(pControl->m_nIndex);
}
// PC 0x006E68B0
void CSWGuiInGameGameplay::OnDefault(CSWGuiControl* pControl)
{
    if (pControl->m_bSelected)
    {
        g_pAppManager->m_pClientExoApp->GetClientOptions()
            ->SetDefaultGameplayOptions();
        SetUpOptions();
    }
}
// PC 0x006E68E0  Xbox 0x0011FA90
void CSWGuiInGameGameplay::OnDifficultyLeft(CSWGuiControl* pControl)
{
    if (pControl->m_bSelected)
    {
        if (m_nDifficulty > 0)
        {
            char nStored = --m_nDifficulty;
            g_pAppManager->m_pClientExoApp->GetClientOptions()->m_nDifficultyLevel =
                nStored;
            SetDifficultyText();
#ifdef _XBOX
            FlashLabel(&m_lblDiffLeft);
#endif
            m_pManager->PlayGuiSound(CSWGuiManager::GUISOUND_ENTERED_DEFAULT);
        }
    }
}
// PC 0x006E6930  Xbox 0x0011FAF0
void CSWGuiInGameGameplay::OnDifficultyRight(CSWGuiControl* pControl)
{
    if (pControl->m_bSelected)
    {
#ifdef _XBOX
        CTwoDimArrays* p2DArrays = g_pRules->m_p2DArrays;
        EXOXBOXASSERT(p2DArrays->m_pDifficultyOptions != NULL);
        if (m_nDifficulty != p2DArrays->m_pDifficultyOptions->GetNumRows() - 2)
#else
        if (m_nDifficulty !=
            g_pRules->m_p2DArrays->m_pDifficultyOptions->m_nNumRows - 2)
#endif
        {
            m_nDifficulty++;
            CClientExoApp* pClient = g_pAppManager->m_pClientExoApp;
            char nStored = m_nDifficulty;
            pClient->GetClientOptions()->m_nDifficultyLevel = nStored;
            SetDifficultyText();
#ifdef _XBOX
            FlashLabel(&m_lblDiffRight);
#endif
            m_pManager->PlayGuiSound(CSWGuiManager::GUISOUND_ENTERED_DEFAULT);
        }
    }
}
// PC 0x006E69A0  Xbox 0x0011FB70
CSWGuiInGameGameplay::CSWGuiInGameGameplay(CSWGuiManager* pManager)
    : CSWGuiPanel(pManager)
{
#ifdef _XBOX
    StartLoadFromLayout("optgameplay");
    InitControl(m_btnDifficulty, "BTN_DIFFICULTY", TRUE);
    InitControl(m_cbInvertCam, "CB_AUTOCENTER", TRUE);
    InitControl(m_cbAutoLevelUp, "CB_LEVELUP", TRUE);
    InitControl(m_cbAutoSave, "CB_AUTOSAVE", TRUE);
    InitControl(m_cbReverse, "CB_REVERSE", TRUE);
    InitControl(m_cbCombatMovement, "CB_DISABLEMOVE", TRUE);
    InitControl(m_lblDiffRight, "LBL_DIFFICULTYRIGHT", TRUE);
    InitControl(m_lblDiffLeft, "LBL_DIFFICULTYLEFT", TRUE);
    InitControl(m_lblA, "LBL_A", TRUE);
    InitControl(m_lblSelect, "LBL_SELECT", TRUE);
    InitControl(m_lblB, "LBL_B", TRUE);
    InitControl(m_lblBack, "LBL_BACK", TRUE);
    InitControl(m_lblTitle, "LBL_TITLE", TRUE);
    InitControl(m_lblRAnalog, "LBL_RANALOG", TRUE);
    InitControl(m_lbxDescription, "LB_DESC", TRUE);
    m_lbxDescription.m_nSelectSound = CSWGuiManager::GUISOUND_ENTERED_DEFAULT;
    StopLoadFromLayout();

    CSWGuiLabel* pProtoLabel = (CSWGuiLabel*)m_lbxDescription.m_pProtoItem;
    m_lblDescription.Initialize(pProtoLabel->m_cExtent, pProtoLabel, 1.0f);

    m_btnDifficulty.AddEvent(GUIEVENT_DPAD_LEFT, this,
                             (PFNGUIEVENT)&CSWGuiInGameGameplay::OnDifficultyLeft);
    m_btnDifficulty.AddEvent(GUIEVENT_DPAD_RIGHT, this,
                             (PFNGUIEVENT)&CSWGuiInGameGameplay::OnDifficultyRight);
    m_btnDifficulty.AddEvent(GUIEVENT_MOUSE_ENTER, this,
                             (PFNGUIEVENT)&CSWGuiInGameGameplay::OnEnterDiff);
    m_btnDifficulty.AddEvent(GUIEVENT_MOUSE_EXIT, this,
                             (PFNGUIEVENT)&CSWGuiInGameGameplay::OnExitDiff);
    m_lblDiffLeft.m_cBorder.m_cParams.m_vColor = CGuiInGame::COLOR_BLUE;
    m_lblDiffRight.m_cBorder.m_cParams.m_vColor = CGuiInGame::COLOR_BLUE;
    m_cbAutoLevelUp.AddEvent(GUIEVENT_A_BUTTON, this,
                             (PFNGUIEVENT)&CSWGuiInGameGameplay::OnAutoLevelUp);
    m_cbAutoLevelUp.AddEvent(GUIEVENT_START_BUTTON, this,
                             (PFNGUIEVENT)&CSWGuiInGameGameplay::OnAutoLevelUp);
    m_cbAutoLevelUp.AddEvent(GUIEVENT_MOUSE_ENTER, this,
                             (PFNGUIEVENT)&CSWGuiInGameGameplay::OnEnterSlot);
    m_cbInvertCam.AddEvent(GUIEVENT_A_BUTTON, this,
                           (PFNGUIEVENT)&CSWGuiInGameGameplay::OnInvertCam);
    m_cbInvertCam.AddEvent(GUIEVENT_START_BUTTON, this,
                           (PFNGUIEVENT)&CSWGuiInGameGameplay::OnInvertCam);
    m_cbInvertCam.AddEvent(GUIEVENT_MOUSE_ENTER, this,
                           (PFNGUIEVENT)&CSWGuiInGameGameplay::OnEnterSlot);
    m_cbAutoSave.AddEvent(GUIEVENT_A_BUTTON, this,
                          (PFNGUIEVENT)&CSWGuiInGameGameplay::OnAutoSave);
    m_cbAutoSave.AddEvent(GUIEVENT_START_BUTTON, this,
                          (PFNGUIEVENT)&CSWGuiInGameGameplay::OnAutoSave);
    m_cbAutoSave.AddEvent(GUIEVENT_MOUSE_ENTER, this,
                          (PFNGUIEVENT)&CSWGuiInGameGameplay::OnEnterSlot);
    m_cbReverse.AddEvent(GUIEVENT_A_BUTTON, this,
                         (PFNGUIEVENT)&CSWGuiInGameGameplay::OnReverse);
    m_cbReverse.AddEvent(GUIEVENT_START_BUTTON, this,
                         (PFNGUIEVENT)&CSWGuiInGameGameplay::OnReverse);
    m_cbReverse.AddEvent(GUIEVENT_MOUSE_ENTER, this,
                         (PFNGUIEVENT)&CSWGuiInGameGameplay::OnEnterSlot);
    m_cbCombatMovement.AddEvent(GUIEVENT_A_BUTTON, this,
                                (PFNGUIEVENT)&CSWGuiInGameGameplay::OnCombatMovement);
    m_cbCombatMovement.AddEvent(GUIEVENT_START_BUTTON, this,
                                (PFNGUIEVENT)&CSWGuiInGameGameplay::OnCombatMovement);
    m_cbCombatMovement.AddEvent(GUIEVENT_MOUSE_ENTER, this,
                                (PFNGUIEVENT)&CSWGuiInGameGameplay::OnEnterSlot);

    m_cbInvertCam.m_nIndex = STRREF_AUTO_CENTER;
    m_cbAutoLevelUp.m_nIndex = STRREF_AUTO_LEVELUP;
    m_cbAutoSave.m_nIndex = STRREF_AUTO_SAVE;
    m_cbReverse.m_nIndex = STRREF_REVERSE_MINIGAME;
    m_cbCombatMovement.m_nIndex = STRREF_COMBAT_MOVEMENT;

    SetActiveControl(&m_btnDifficulty, FALSE);
    m_nDifficulty =
        g_pAppManager->GetClientExoApp()->GetClientOptions()->m_nDifficultyLevel;
    SetDifficultyText();
    BOOL bAutoLevelUp =
        g_pAppManager->GetClientExoApp()->GetClientOptions()->m_bAutoLevelUpNPCs;
    CSWGuiButtonToggle* pToggle1 = m_cbAutoLevelUp.AsButtonToggle();
    pToggle1->m_bIsSelected = bAutoLevelUp;
    BOOL bAutoCenter =
        g_pAppManager->GetClientExoApp()->GetClientOptions()->m_bMouseLook;
    CSWGuiButtonToggle* pToggle2 = m_cbInvertCam.AsButtonToggle();
    pToggle2->m_bIsSelected = bAutoCenter;
    BOOL bAutoSave =
        g_pAppManager->GetClientExoApp()->GetClientOptions()->m_bAutoSave;
    CSWGuiButtonToggle* pToggle3 = m_cbAutoSave.AsButtonToggle();
    pToggle3->m_bIsSelected = bAutoSave;
    BOOL bReverse =
        g_pAppManager->GetClientExoApp()->GetClientOptions()->m_bReverseMinigameYAxis;
    CSWGuiButtonToggle* pToggle4 = m_cbReverse.AsButtonToggle();
    pToggle4->m_bIsSelected = bReverse;
    BOOL bCombatMovement =
        g_pAppManager->GetClientExoApp()->GetClientOptions()->m_bCombatMovement;
    CSWGuiButtonToggle* pToggle5 = m_cbCombatMovement.AsButtonToggle();
    pToggle5->m_bIsSelected = bCombatMovement;
#else
    StartLoadFromLayout("optgameplay");
    InitControl(m_btnDifficulty, "BTN_DIFFICULTY", TRUE);
    InitControl(m_btnDiffRight, "BTN_DIFFRIGHT", TRUE);
    InitControl(m_btnDiffLeft, "BTN_DIFFLEFT", TRUE);
    InitControl(m_cbInvertCam, "CB_INVERTCAM", TRUE);
    InitControl(m_cbAutoLevelUp, "CB_LEVELUP", TRUE);
    InitControl(m_cbAutoSave, "CB_AUTOSAVE", TRUE);
    InitControl(m_cbReverse, "CB_REVERSE", TRUE);
    InitControl(m_cbCombatMovement, "CB_DISABLEMOVE", TRUE);
    InitControl(m_sliMouseSen, "SLI_MOUSESEN", TRUE);
    InitControl(m_lblMouseSen, "LBL_MOUSESEN", TRUE);
    InitControl(m_lblTitle, "LBL_TITLE", TRUE);
    InitControl(m_lbxDescription, "LB_DESC", TRUE);
    InitControl(m_btnBack, "BTN_BACK", TRUE);
    InitControl(m_btnDefault, "BTN_DEFAULT", TRUE);
    InitControl(m_btnKeyMap, "BTN_KEYMAP", TRUE);
    InitControl(m_btnMouse, "BTN_MOUSE", TRUE);
    m_lbxDescription.m_nSelectSound = CSWGuiManager::GUISOUND_ENTERED_DEFAULT;
    StopLoadFromLayout();

    m_lblDescription.Initialize(m_lbxDescription.m_pProtoItem->m_cExtent,
                                (CSWGuiLabel*)m_lbxDescription.m_pProtoItem,
                                1.0f);

    m_btnDifficulty.AddEvent(GUIEVENT_DPAD_LEFT, this,
                             (PFNGUIEVENT)&CSWGuiInGameGameplay::OnDifficultyLeft);
    m_btnDifficulty.AddEvent(GUIEVENT_DPAD_RIGHT, this,
                             (PFNGUIEVENT)&CSWGuiInGameGameplay::OnDifficultyRight);
    m_btnDifficulty.AddEvent(GUIEVENT_MOUSE_ENTER, this,
                             (PFNGUIEVENT)&CSWGuiInGameGameplay::OnEnterDiff);
    m_btnDifficulty.AddEvent(GUIEVENT_MOUSE_EXIT, this,
                             (PFNGUIEVENT)&CSWGuiInGameGameplay::OnExitDiff);
    m_btnDiffLeft.SetFocusable(FALSE);
    m_btnDiffLeft.AddEvent(GUIEVENT_A_BUTTON, this,
                           (PFNGUIEVENT)&CSWGuiInGameGameplay::OnDifficultyLeft);
    m_btnDiffRight.SetFocusable(FALSE);
    m_btnDiffRight.AddEvent(GUIEVENT_A_BUTTON, this,
                            (PFNGUIEVENT)&CSWGuiInGameGameplay::OnDifficultyRight);
    m_cbAutoLevelUp.AddEvent(GUIEVENT_A_BUTTON, this,
                             (PFNGUIEVENT)&CSWGuiInGameGameplay::OnAutoLevelUp);
    m_cbAutoLevelUp.AddEvent(GUIEVENT_START_BUTTON, this,
                             (PFNGUIEVENT)&CSWGuiInGameGameplay::OnAutoLevelUp);
    m_cbAutoLevelUp.AddEvent(GUIEVENT_MOUSE_ENTER, this,
                             (PFNGUIEVENT)&CSWGuiInGameGameplay::OnEnterSlot);
    m_cbInvertCam.AddEvent(GUIEVENT_A_BUTTON, this,
                           (PFNGUIEVENT)&CSWGuiInGameGameplay::OnInvertCam);
    m_cbInvertCam.AddEvent(GUIEVENT_START_BUTTON, this,
                           (PFNGUIEVENT)&CSWGuiInGameGameplay::OnInvertCam);
    m_cbInvertCam.AddEvent(GUIEVENT_MOUSE_ENTER, this,
                           (PFNGUIEVENT)&CSWGuiInGameGameplay::OnEnterSlot);
    m_cbAutoSave.AddEvent(GUIEVENT_A_BUTTON, this,
                          (PFNGUIEVENT)&CSWGuiInGameGameplay::OnAutoSave);
    m_cbAutoSave.AddEvent(GUIEVENT_START_BUTTON, this,
                          (PFNGUIEVENT)&CSWGuiInGameGameplay::OnAutoSave);
    m_cbAutoSave.AddEvent(GUIEVENT_MOUSE_ENTER, this,
                          (PFNGUIEVENT)&CSWGuiInGameGameplay::OnEnterSlot);
    m_cbReverse.AddEvent(GUIEVENT_A_BUTTON, this,
                         (PFNGUIEVENT)&CSWGuiInGameGameplay::OnReverse);
    m_cbReverse.AddEvent(GUIEVENT_START_BUTTON, this,
                         (PFNGUIEVENT)&CSWGuiInGameGameplay::OnReverse);
    m_cbReverse.AddEvent(GUIEVENT_MOUSE_ENTER, this,
                         (PFNGUIEVENT)&CSWGuiInGameGameplay::OnEnterSlot);
    m_cbCombatMovement.AddEvent(GUIEVENT_A_BUTTON, this,
                                (PFNGUIEVENT)&CSWGuiInGameGameplay::OnCombatMovement);
    m_cbCombatMovement.AddEvent(GUIEVENT_START_BUTTON, this,
                                (PFNGUIEVENT)&CSWGuiInGameGameplay::OnCombatMovement);
    m_cbCombatMovement.AddEvent(GUIEVENT_MOUSE_ENTER, this,
                                (PFNGUIEVENT)&CSWGuiInGameGameplay::OnEnterSlot);
    m_btnKeyMap.SetFocusable(FALSE);
    m_btnKeyMap.AddEvent(GUIEVENT_A_BUTTON, this, (PFNGUIEVENT)&CSWGuiInGameGameplay::OnKeyMap);
    m_btnMouse.SetFocusable(FALSE);
    m_btnMouse.AddEvent(GUIEVENT_A_BUTTON, this, (PFNGUIEVENT)&CSWGuiInGameGameplay::OnMouse);
    m_btnBack.SetFocusable(FALSE);
    m_btnBack.AddEvent(GUIEVENT_A_BUTTON, this,
                       (PFNGUIEVENT)&CSWGuiPanel::OnBButtonPressed);
    m_btnDefault.SetFocusable(FALSE);
    m_btnDefault.AddEvent(GUIEVENT_A_BUTTON, this, (PFNGUIEVENT)&CSWGuiInGameGameplay::OnDefault);

    m_cbInvertCam.m_nIndex = STRREF_INVERT_CAMERA;
    m_cbAutoLevelUp.m_nIndex = STRREF_AUTO_LEVELUP;
    m_cbAutoSave.m_nIndex = STRREF_AUTO_SAVE;
    m_cbReverse.m_nIndex = STRREF_REVERSE_MOUSE;
    m_cbCombatMovement.m_nIndex = STRREF_COMBAT_MOVEMENT;
    m_btnMouse.m_nIndex = STRREF_MOUSE_OPTIONS;
    m_btnKeyMap.m_nIndex = STRREF_KEYMAP_OPTIONS;

    SetActiveControl(&m_btnDifficulty, FALSE);
    SetUpOptions();
#endif
}

#ifdef _XBOX
// Xbox 0x0011F9E0
void CSWGuiInGameGameplay::FlashLabel(CSWGuiLabel* pLabel)
{
    int nCount = m_aFlashes.num;
    for (int i = 0; i < nCount; i++)
    {
        if (m_aFlashes[i].m_pLabel == pLabel)
        {
            m_aFlashes[i].m_fTime = 0.25f;
            return;
        }
    }
    m_aFlashes.SetSize(nCount + 1);
    m_aFlashes[nCount].m_pLabel = pLabel;
    m_aFlashes[nCount].m_fTime = 0.25f;
    pLabel->m_cBorder.m_cParams.m_vColor = CGuiInGame::COLOR_YELLOW;
}
// Xbox 0x0011F4D0
void CSWGuiInGameGameplay::Draw(float fElapsed)
{
    for (int i = m_aFlashes.num - 1; i >= 0; i--)
    {
        m_aFlashes[i].m_fTime -= fElapsed;
        if (m_aFlashes[i].m_fTime <= 0.0f)
        {
            m_aFlashes[i].m_pLabel->m_cBorder.m_cParams.m_vColor =
                CGuiInGame::COLOR_BLUE;
            m_aFlashes.DelIndex(i);
        }
    }
    CSWGuiPanel::Draw(fElapsed);
}
#endif

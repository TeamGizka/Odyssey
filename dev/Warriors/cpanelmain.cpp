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
#include "cpanelmain.h"
#include "cguifade.h"
#include "cpanelhelpbar.h"
#include "cinputtypemanager.h"
#include "cappbase.h"
#include "ccampaign.h"
#include "croom.h"
#include "cguiareatransition.h"
#include "cwartlktable.h"
#include "cobjectid.h"
#include "../Aurora/aurgui.h"
#include "../Aurora/aurrenderdx.h"
#include "cpanelcombatstyleselector.h"
// PC 0x00563630
CGuiInputPanic::CGuiInputPanic(CManagerWarriors* pManager)
    : CGuiPanel(pManager)
{
    StartLoadFromLayout("inputpanic");
    InitControl(m_lblPanic, "LabelPanic", TRUE);
    AddEvent(GUIEVENT_ACTIVATE, this, (PFNGUIEVENT)&CGuiInputPanic::OnButton);
    AddEvent(GUIEVENT_MOUSE_CLICK, this, (PFNGUIEVENT)&CGuiInputPanic::OnButton);
    StopLoadFromLayout();

    m_bWasPaused = g_pAppBase->m_bGamePaused;
    g_pAppBase->SetGamePaused(TRUE, FALSE);
    ResizeToFit();
}

// TODO 0x005616E0 CGuiInputPanic::OnButton (L210): needs CXbInput in CAppBase

// PC 0x0055BD00
void CGuiInputPanic::ResizeToFit()
{
    int nMaxWidth = 2 * g_nScreenWidth / 3;
    int nWidth = g_nScreenWidth + 1;
    int nLines = 0;
    while (nWidth > nMaxWidth)
    {
        nLines++;
        nWidth = m_lblPanic.m_cText.GetIdealWidth(nLines);
    }

    CGuiExtent cExtent = m_lblPanic.m_cExtent;
    cExtent.m_nWidth = nWidth;
    m_lblPanic.SetExtent(cExtent);

    int nHeight = m_lblPanic.m_cText.GetIdealHeight(-1);
    cExtent.m_nLeft = 16;
    cExtent.m_nTop = 16;
    cExtent.m_nHeight = nHeight;
    m_lblPanic.SetExtent(cExtent);

    CGuiExtent cPanelExtent = m_cExtent;
    cPanelExtent.m_nLeft = (640 - cExtent.m_nWidth) / 2;
    cPanelExtent.m_nTop = (480 - cExtent.m_nHeight) / 2;
    cPanelExtent.m_nWidth = nWidth + 32;
    cPanelExtent.m_nHeight = nHeight + 32;
    SetExtent(cPanelExtent);
}

// PC 0x0055BE10
CGuiAreaTransition::CGuiAreaTransition(CManagerWarriors* pManager)
    : CGuiPanel(pManager)
{
    StartLoadFromLayout("areatrans");
    InitControl(m_lblAreaTrans, "LabelAreaTrans", TRUE);
    StopLoadFromLayout();
    SetActiveControl(&m_lblAreaTrans, FALSE);
}

// PC 0x0055E0A0
CPanelConversationEntry::CPanelConversationEntry(CManagerWarriors* pManager)
    : CGuiPanel(pManager)
{
    m_nPanelSize = PANEL_SIZE_SMALL;
    StartLoadFromLayout("lti_convoent");
    InitControl(m_lbEntry, "lbMain", TRUE);
    AddEvent(GUIEVENT_RSTICK_UP, this, (PFNGUIEVENT)&CPanelConversationEntry::OnRStickUp);
    AddEvent(GUIEVENT_RSTICK_DOWN, this, (PFNGUIEVENT)&CPanelConversationEntry::OnRStickDown);
    StopLoadFromLayout();
    SetActiveControl(&m_lbEntry, FALSE);

    CGuiExtent cListExtent = m_lbEntry.m_cExtent;
    m_nListTop = cListExtent.m_nTop;
    m_nListBottomMargin = m_cExtent.m_nHeight - cListExtent.m_nHeight - cListExtent.m_nTop;

    CGuiExtent cExtent = m_cExtent;
    cExtent.m_nHeight = 0;
    SetExtent(cExtent);
}

// PC 0x0055BF20
void CPanelConversationEntry::OnRStickUp(CGuiControl* pControl, long nParam)
{
    if (nParam == 1 || nParam == 3)
    {
        m_lbEntry.HandleInputEvent(GUIEVENT_UP, 1);
    }
}

// PC 0x0055BF50
void CPanelConversationEntry::OnRStickDown(CGuiControl* pControl, long nParam)
{
    if (nParam == -1 || nParam == -3)
    {
        m_lbEntry.HandleInputEvent(GUIEVENT_DOWN, 1);
    }
}

// PC 0x0055BED0
void CPanelConversationEntry::Draw(float fElapsed)
{
    int bEnabled = m_lbEntry.m_bEnabled;
    if (m_cEventScheduler.GetNumPendingEvents())
    {
        m_lbEntry.m_bEnabled = FALSE;
    }
    CGuiPanel::Draw(fElapsed);
    m_lbEntry.m_bEnabled = bEnabled;
}

// PC 0x00560540
void CPanelConversationEntry::SetEntry(const CExoLocString& lsText, unsigned long oidSpeaker, unsigned char nGender)
{
    CGuiManager::m_MouseInfo.HideMouseCursor();

    CExoString sText;
    sText = lsText.GetString(nGender);

    CGameObject* pSpeaker = g_pAppBase->GetCampaign()->GetGameObject(oidSpeaker);
    CWarTlkTable* pTlkTable = g_pAppBase->m_pTlkTable;
    pTlkTable->m_pObject = pSpeaker;
    pTlkTable->m_currentGender = pTlkTable->GetObjectGender();
    pTlkTable->m_bUseObject = FALSE;
    pTlkTable->m_nReserved88 = 0;
    pTlkTable->ParseStrInternal(sText);

    CGuiControl* pProto = m_lbEntry.m_pProtoItem;
    CGuiLabel* pLabel = new CGuiLabel();
    pLabel->Initialize(pProto->m_cExtent, (CGuiLabel*)pProto);
    pLabel->m_cText.m_cParams.SetText(sText);
    CGuiExtent cExtent = pLabel->m_cExtent;
    cExtent.m_nHeight = pLabel->m_cText.GetIdealHeight(-1);
    pLabel->SetExtent(cExtent);
    m_lbEntry.AddControls((CGuiControl**)&pLabel, 1, TRUE, FALSE, FALSE, TRUE);
    ResizePanel(0.0f);
}

// PC 0x0055E260
void CPanelConversationEntry::ResizePanel(float fDuration)
{
    CGuiControl* pControl = m_lbEntry.GetControl(0);
    if (pControl != NULL)
    {
        int nIdealHeight = ((CGuiLabel*)pControl)->m_cText.GetIdealHeight(-1);
        int nHeight = m_lbEntry.m_bEnabled ? nIdealHeight : 0;
        if (nHeight > 0)
        {
            nHeight += m_nListTop + m_nListBottomMargin;
        }
        int nPanelHeight = GetPanelSizeHeight();
        CGuiExtent cPanelExtent = m_cExtent;
        CGuiExtent cListExtent = m_lbEntry.m_cExtent;
        if (nHeight <= nPanelHeight || nHeight >= nPanelHeight + (nPanelHeight >> 2))
        {
            nHeight = GetPanelSizeHeight();
        }
        cPanelExtent.m_nHeight = nHeight;
        cListExtent.m_nHeight = nHeight - m_nListBottomMargin - m_nListTop;
        if (nIdealHeight < cListExtent.m_nHeight)
        {
            nIdealHeight = cListExtent.m_nHeight;
        }

        CGuiExtent cItemExtent = pControl->m_cExtent;
        cItemExtent.m_nHeight = nIdealHeight;
        pControl->SetExtent(cItemExtent);
        m_lbEntry.m_bItemsOversized = nIdealHeight > cListExtent.m_nHeight;

        m_cEventScheduler.AddEventMove(m_cExtent, cPanelExtent, fDuration, 0.0f, GUI_EVENT_TYPE_REPLACE);
        m_lbEntry.m_cEventScheduler.AddEventMove(m_lbEntry.m_cExtent, cListExtent, fDuration, 0.0f, GUI_EVENT_TYPE_REPLACE);
    }
    else
    {
        CGuiExtent cPanelExtent = m_cExtent;
        CGuiExtent cListExtent = m_lbEntry.m_cExtent;
        cPanelExtent.m_nHeight = GetPanelSizeHeight();
        cListExtent.m_nHeight = cPanelExtent.m_nHeight - cListExtent.m_nTop;
        m_cEventScheduler.AddEventMove(m_cExtent, cPanelExtent, fDuration, 0.0f, GUI_EVENT_TYPE_REPLACE);
        m_lbEntry.m_cEventScheduler.AddEventMove(m_lbEntry.m_cExtent, cListExtent, fDuration, 0.0f, GUI_EVENT_TYPE_REPLACE);
    }
}

// PC 0x0055E4A0
void CPanelConversationEntry::SetPanelSize(ePanelSize nPanelSize, float fScale)
{
    if (nPanelSize != m_nPanelSize)
    {
        m_nPanelSize = nPanelSize;
        ResizePanel(fScale);
    }
}

// PC 0x0055BF80
CExoString CPanelConversationEntry::GetEntryText()
{
    CExoString sText;
    CGuiLabel* pLabel = (CGuiLabel*)m_lbEntry.GetControl(0);
    if (pLabel)
    {
        sText = pLabel->m_cText.m_cParams.m_sText;
    }
    return sText;
}

// PC 0x005606D0
CPanelConversationReply::CPanelConversationReply(CManagerWarriors* pManager)
    : CGuiPanel(pManager)
{
    m_bNoReplies = TRUE;
    m_oidPlayer = CObjectId::INVALID_ID;
    m_oidOwner = (unsigned long)-1;
    m_nSelectedReply = -1;
    StartLoadFromLayout("lti_convorep");
    InitControl(m_lbReplies, "ListBoxReply", TRUE);
    InitControl(m_lblArrowLeft, "LabelArrowLeft", TRUE);
    InitControl(m_lblArrowRight, "LabelArrowRight", TRUE);
    AddEvent(GUIEVENT_RSTICK_UP, this, (PFNGUIEVENT)&CPanelConversationReply::OnRStickUp);
    AddEvent(GUIEVENT_RSTICK_DOWN, this, (PFNGUIEVENT)&CPanelConversationReply::OnRStickDown);
    StopLoadFromLayout();
    SetActiveControl(&m_lbReplies, FALSE);
    m_lblArrowLeft.m_bEnabled = FALSE;
    m_lblArrowRight.m_bEnabled = FALSE;

    m_nListTop = m_lbReplies.m_cExtent.m_nTop;
    m_nListBottomMargin = m_cExtent.m_nHeight - m_lbReplies.m_cExtent.m_nHeight - m_nListTop;
    m_lbReplies.m_bClipItems = TRUE;

    CGuiExtent cExtent = m_cExtent;
    cExtent.m_nTop += cExtent.m_nHeight;
    cExtent.m_nHeight = 0;
    SetExtent(cExtent);
    m_bReplying = FALSE;
    m_lbReplies.m_bMouseScrolling = TRUE;
}

// PC 0x0055E770
void CPanelConversationReply::OnRStickUp(CGuiControl* pControl, long nParam)
{
    if (m_pManager->AsWarriorsManager()->m_pPanels[PANEL_CONVERSATION_ENTRY])
    {
        m_pManager->AsWarriorsManager()->m_pPanels[PANEL_CONVERSATION_ENTRY]->HandleInputEvent(GUIEVENT_RSTICK_UP, nParam);
    }
}

// PC 0x0055E7B0
void CPanelConversationReply::OnRStickDown(CGuiControl* pControl, long nParam)
{
    if (m_pManager->AsWarriorsManager()->m_pPanels[PANEL_CONVERSATION_ENTRY])
    {
        m_pManager->AsWarriorsManager()->m_pPanels[PANEL_CONVERSATION_ENTRY]->HandleInputEvent(GUIEVENT_RSTICK_DOWN, nParam);
    }
}

// PC 0x0055C010
CGuiObject* CPanelConversationReply::HitCheckMouse(int nX, int nY)
{
    CGuiPanel::HitCheckMouse(nX, nY);
    return this;
}

// PC 0x0055E4C0
void CPanelConversationReply::HandleInputEvent(int nEvent, long nParam)
{
    if (m_bReplying)
    {
        if (nEvent == GUIEVENT_MOUSE_DOWN)
        {
            if (m_lbReplies.GetSelectedControl() != NULL)
            {
                OnSelectButton(m_lbReplies.GetSelectedControl(), 1);
            }
            return;
        }
        CGuiPanel::HandleInputEvent(nEvent, nParam);
        return;
    }

    if (!m_bNoReplies && m_lbReplies.GetNumItems() > 0)
    {
        CGuiManager::m_MouseInfo.ShowMouseCursor();
    }
    CGuiPanel::HandleInputEvent(nEvent, nParam);
}

// PC 0x0055E540
void CPanelConversationReply::SetExtent(const CGuiExtent& cExtent)
{
    CGuiPanel::SetExtent(cExtent);
    CGuiPanel* pPanel = m_pManager->AsWarriorsManager()->m_pPanels[PANEL_CUTSCENE_SKIP];
    if (pPanel)
    {
        CGuiExtent cPanelExtent = pPanel->m_cExtent;
        cPanelExtent.m_nTop = m_cExtent.m_nTop - cPanelExtent.m_nHeight;
        pPanel->SetExtent(cPanelExtent);
    }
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

// PC 0x00560B90
void CPanelConversationReply::SetPanelSize(ePanelSize nPanelSize, float fScale)
{
    if (nPanelSize != m_nPanelSize)
    {
        m_nPanelSize = nPanelSize;
        ResizePanel(fScale);
    }
}

// PC 0x0055C260
void CPanelConversationReply::OnExitButton(CGuiControl* pControl, long nParam)
{
    CGuiLabelHilight* pLabel = pControl->AsLabelHilight();
    if (pLabel)
    {
        pLabel->m_cText.m_cParams.SetColor(Vector(0.91f, 0.91f, 0.91f));
    }
}

// PC 0x0055C2A0
CPanelFloatingText::CPanelFloatingText(CManagerWarriors* pManager)
    : CGuiPanel(pManager)
{
    StartLoadFromLayout("floatingtext");
    InitControl(m_lblText, "LabelFloatingText", TRUE);
    InitControl(m_lblClose, "LabelClose", TRUE);

    CExoString sClose = m_lblClose.m_cText.m_cParams.m_sText;
    CWarTlkTable* pTlkTable = g_pAppBase->m_pTlkTable;
    pTlkTable->m_pObject = NULL;
    pTlkTable->m_currentGender = pTlkTable->GetObjectGender();
    pTlkTable->m_bUseObject = TRUE;
    pTlkTable->m_nReserved88 = 0;
    pTlkTable->ParseStrInternal(sClose);
    CAurGUIStringInternal* pString = m_lblClose.m_cText.m_pString;
    pString->SetString(sClose.CStr());

    StopLoadFromLayout();
    SetActiveControl(&m_lblText, FALSE);
    m_nRight = m_cExtent.m_nLeft + m_cExtent.m_nWidth;
    m_nBottom = m_cExtent.m_nTop + m_cExtent.m_nHeight;
    m_nWidth = m_cExtent.m_nWidth;
    m_oidSpeaker = (unsigned long)-1;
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

// PC 0x00560520
void CManagerWarriors::SetHelpBarText(unsigned int nStrRef)
{
    CPanelHelpBar* pHelpBar = (CPanelHelpBar*)m_pPanels[PANEL_HELP_BAR];
    if (pHelpBar)
    {
        pHelpBar->SetHelpText(nStrRef);
    }
}

// PC 0x0055C8D0
CPanelCurrentSelectedObject::CPanelCurrentSelectedObject(CManagerWarriors* pManager)
    : CGuiPanel(pManager)
{
    StartLoadFromLayout("lti_curselobj");
    InitControl(m_lblName, "LabelCurSelObj", TRUE);
    StopLoadFromLayout();
    {
        CExoString sText("");
        CGuiLabel* pLabel = m_lblName.AsLabel();
        pLabel->m_cText.m_cParams.SetText(sText);
    }
    m_cEventScheduler.AddEventFade(0.0f, 0.0f, 1.0f, 0.0f, 0.0f, GUI_EVENT_TYPE_REPLACE);
    m_bFadedOut = FALSE;
}

// PC 0x0055CC10
void CPanelCurrentSelectedObject::Pulse()
{
    CExoString sText = m_lblName.AsLabel()->m_cText.m_cParams.m_sText;
    if (sText.GetLength() > 0)
    {
        float fAlpha = m_lblName.m_cBorder.m_cParams.m_fHilightAlpha;
        GuiEventType nType = GUI_EVENT_TYPE_REPLACE;
        if (fAlpha < 1.0f)
        {
            float fDelay = (1.0f - fAlpha) * 0.125f;
            m_lblName.m_cEventScheduler.AddEventFade(fAlpha, 1.0f, 0.1f, fDelay, 0.0f, nType);
            nType = GUI_EVENT_TYPE_APPEND;
        }
        m_lblName.m_cEventScheduler.AddEventFade(1.0f, 0.7f, 0.1f, 0.125f, 5.0f, nType);
    }
}

// PC 0x0055CD00
void CPanelCurrentSelectedObject::SetExtent(const CGuiExtent& cExtent)
{
    CGuiPanel::SetExtent(cExtent);
    m_lblName.SetExtent(CGuiExtent(0, 0, cExtent.m_nWidth, cExtent.m_nHeight));
}

// PC 0x0055EC80
void CPanelCurrentSelectedObject::Draw(float fElapsed)
{
    if (m_pManager->AsWarriorsManager()->m_pPanels[PANEL_FLOATING_TEXT] == NULL)
    {
        CGuiPanel::Draw(fElapsed);
    }
}

// PC 0x0055CD50
CPanelSaveInProgress::CPanelSaveInProgress(CManagerWarriors* pManager)
    : CGuiPanel(pManager)
{
    StartLoadFromLayout("saveinprog");
    InitControl(m_lblSaveInProgress, "LabelSaveInProgress", TRUE);
    StopLoadFromLayout();
    m_nFrames = 0;
    m_bSaved = false;
    m_fTimeLeft = 3.0f;
}

// PC 0x00561C10
void CPanelSaveInProgress::Draw(float fElapsed)
{
    CCampaign* pCampaign = g_pAppBase->m_pCampaign;
    CGuiPanel::Draw(fElapsed);
    if (!m_bSaved && m_nFrames > 1)
    {
        g_pAppBase->GetGuiManager()->DeletePanel(PANEL_IN_GAME_LOOP);
        AurGUIStopLayer();
        pCampaign->Save(m_sSaveName, 0);
        AurGUIStartLayer();
        m_bSaved = true;
    }
    if (m_bSaved && m_nFrames > 15 && m_fTimeLeft < 0.0f)
    {
        g_pAppBase->GetGuiManager()->DeletePanel(PANEL_SAVE_IN_PROGRESS);
    }
    m_nFrames++;
    m_fTimeLeft -= fElapsed;
}

// PC 0x0055CF80
void CPanelCharacterRecord::OnY(CGuiControl* pControl, long nParam)
{
    if (nParam == 1 || nParam == (long)&CGuiManager::m_MouseInfo)
    {
        m_pManager->AsWarriorsManager()->NewPanel(PANEL_CONVERSATION_STATS, 0);
    }
}

// PC 0x0055CF10
void CPanelCharacterRecord::OnProgressButton(CGuiControl* pControl, long nParam)
{
    if (nParam == 1 || nParam == (long)&CGuiManager::m_MouseInfo)
    {
        g_pAppBase->GetGuiManager()->NewPanel(PANEL_CHARACTER_PROGRESS, 0);
    }
}

// PC 0x0055CF50
void CPanelCharacterRecord::OnLevelUp(CGuiControl* pControl, long nParam)
{
    if (nParam == 1 || nParam == (long)&CGuiManager::m_MouseInfo)
    {
        m_pManager->AsWarriorsManager()->NewPanel(PANEL_CHARACTER_LEVEL_UP, 0);
    }
}

// PC 0x00560C50
void CPanelCharacterRecord::SetExtent(const CGuiExtent& cExtent)
{
    CGuiPanel::SetExtent(cExtent);
    PlaceModelView();
}

// PC 0x00563550
void CPanelCharacterLevelUp::OnRightControl(CGuiControl* pControl, long nParam)
{
    if (nParam == 1 && !pControl->AsButton() && m_nPointsRemaining > 0)
    {
        AdjustCurrent(1);
        if (m_nPointsRemaining <= 0)
        {
            m_fAddPointAlpha = 1.0f;
        }
        else
        {
            m_fAddPointAlpha = 0.3f;
        }
    }
}

// PC 0x00563520
void CPanelCharacterLevelUp::OnLeftControl(CGuiControl* pControl, long nParam)
{
    if (nParam == -1 && !pControl->AsButton())
    {
        AdjustCurrent(-1);
        m_fAddPointAlpha = 0.3f;
    }
}

// PC 0x00560E90
void CPanelCharacterLevelUp::OnRecommendedConfirmed(CGuiControl* pControl, long nParam)
{
    DoRecommended();
}

// PC 0x00560E70
void CPanelCharacterLevelUp::OnRemovePoint(CGuiControl* pControl, long nParam)
{
    AdjustCurrent(-1);
    m_fAddPointAlpha = 0.3f;
}

// PC 0x00560E30
void CPanelCharacterLevelUp::OnAddPoint(CGuiControl* pControl, long nParam)
{
    if (m_nPointsRemaining > 0)
    {
        AdjustCurrent(1);
        if (m_nPointsRemaining <= 0)
        {
            m_fAddPointAlpha = 1.0f;
        }
        else
        {
            m_fAddPointAlpha = 0.3f;
        }
    }
}

// PC 0x00560E10
void CPanelCharacterLevelUp::SetExtent(const CGuiExtent& cExtent)
{
    CGuiPanel::SetExtent(cExtent);
    PlaceModelView();
}

// PC 0x005634F0
void CPanelCharacterLevelUp::OnAbortAccept(CGuiControl* pControl, long nParam)
{
    g_pAppBase->GetGuiManager()->DeletePanel(PANEL_CHARACTER_LEVEL_UP);
    g_pAppBase->GetGuiManager()->DeletePanel(PANEL_CONFIRMATION);
}

// PC 0x00563600
void CPanelCharacterProgress::OnBackButton(CGuiControl* pControl, long nParam)
{
    if (nParam == 1 || nParam == (long)&CGuiManager::m_MouseInfo)
    {
        g_pAppBase->GetGuiManager()->DeletePanel(PANEL_CHARACTER_PROGRESS);
    }
}

// PC 0x0055D540
void CPanelCharacterProgress::OnUp(CGuiControl* pControl, long nParam)
{
    if (nParam == 1 || nParam == 3)
    {
        m_lbProgress.HandleInputEvent(GUIEVENT_SCROLL_UP, nParam);
    }
}

// PC 0x0055D570
void CPanelCharacterProgress::OnDown(CGuiControl* pControl, long nParam)
{
    if (nParam == -1 || nParam == -3)
    {
        m_lbProgress.HandleInputEvent(GUIEVENT_SCROLL_DOWN, nParam);
    }
}

// PC 0x0055D5A0
void CPanelCharacterProgress::OnPageUp(CGuiControl* pControl, long nParam)
{
    if (nParam == 1 || nParam == 3)
    {
        m_lbProgress.HandleInputEvent(GUIEVENT_PAGE_UP, nParam);
    }
}

// PC 0x0055D5D0
void CPanelCharacterProgress::OnPageDown(CGuiControl* pControl, long nParam)
{
    if (nParam == 1 || nParam == 3)
    {
        m_lbProgress.HandleInputEvent(GUIEVENT_PAGE_DOWN, nParam);
    }
}

// PC 0x0055D600
CPanelStyleTraining::CPanelStyleTraining(CManagerWarriors* pManager)
    : CGuiPanel(pManager)
{
    StartLoadFromLayout("styletrain");
    InitControl(m_lblText, "LabelText", TRUE);
    StopLoadFromLayout();
}

// PC 0x0055F9A0
CPanelPaused::CPanelPaused(CManagerWarriors* pManager)
    : CGuiPanel(pManager)
{
    StartLoadFromLayout("paused");
    InitControl(m_lblPaused, "Label1", TRUE);
    StopLoadFromLayout();
    m_bWantsInput = FALSE;
    m_fAlpha = 0.0f;
    m_cEventScheduler.AddEventFade(0.0f, 1.0f, 0.02f, 0.75f, 0.0f, GUI_EVENT_TYPE_APPEND);
    ResizeHorizontally();
}

// PC 0x0055D6C0
void CPanelPaused::ResizeHorizontally()
{
    CGuiExtent cExtent = m_cExtent;
    cExtent.m_nWidth = m_lblPaused.m_cText.GetIdealWidth(1) + 50;
    cExtent.m_nHeight = m_lblPaused.m_cText.GetIdealHeight(-1) + 14;
    cExtent.m_nLeft = (640 - cExtent.m_nWidth) / 2;
    SetExtent(cExtent);

    CGuiExtent cLabelExtent = m_lblPaused.m_cExtent;
    cLabelExtent.m_nLeft = 0;
    cLabelExtent.m_nTop = 0;
    cLabelExtent.m_nWidth = cExtent.m_nWidth;
    cLabelExtent.m_nHeight = cExtent.m_nHeight;
    m_lblPaused.SetExtent(cLabelExtent);
}

// PC 0x0055D780
CManagerWarriors::CManagerWarriors()
    : m_nHiddenInGameGUIs(0)
{
    m_nScreenWidth = 640;
    m_nScreenHeight = 480;
    m_pFade = NULL;
    m_pKeyBoard = NULL;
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
    delete m_pKeyBoard;
    m_pKeyBoard = NULL;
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

    if (m_pKeyBoard)
    {
        delete m_pKeyBoard;
        m_pKeyBoard = NULL;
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
        ePanelTypes nType = g_pAppBase->GetGuiManager()->GetPanelType(pPanel);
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
        pAppBase->m_nFadeEndTime = g_pExoBase->GetExoTimers()->GetHighResolutionTimer();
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

// PC 0x0055BC70
CPanelStatic::CPanelStatic(CGuiManager* pManager)
    : CGuiPanel(pManager)
{
    memset(m_abImageShown, 0, sizeof(m_abImageShown));
    StartLoadFromLayout("staticpanel");
    StopLoadFromLayout();
}

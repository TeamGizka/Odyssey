///////////////////////////////////////////////////////////////////////////////
//  cpanelmessage.cpp
//
//  The review of the messages of the game: the last lines of conversation,
//  their speakers, and the voice of the chosen one.
///////////////////////////////////////////////////////////////////////////////

#include "exobase.h"
#include "cpanelmessage.h"
#include "cappbase.h"
#include "ccampaign.h"
#include "cplayercreature.h"
#include "cwartlktable.h"

#define STRREF_HELP_HEAR        130070
#define STRREF_HELP_BACK        130071
#define STRREF_HELP_MESSAGE     130072

// The hear button is this faint while the chosen line has no voice.
#define MESSAGE_NO_VOICE_ALPHA  0.3f

#define MESSAGE_BUTTON_MARGIN   14

// An analog button sends how far it is down, a digital one 1 or -1.
static BOOL IsAnalogPressed(long nParam)
{
    return nParam < -1 || nParam > 1;
}

// PC 0x0056BC80
CPanelMessage::CPanelMessage(CManagerWarriors* pManager)
    : CGuiPanel(pManager)
{
    CGuiExtent cExtent;
    CExoArrayList<CGuiControl*> lChoices;

    StartLoadFromLayout("lti_message");
    InitControl(m_btnHear, "ButtonHear", TRUE);
    InitControl(m_btnBack, "ButtonBack", TRUE);
    int nWidth = m_btnHear.m_cText.GetIdealWidth(1) + MESSAGE_BUTTON_MARGIN;
    CGuiExtent cButtonExtent = m_btnHear.m_cExtent;
    if (nWidth > cButtonExtent.m_nWidth)
    {
        cButtonExtent.m_nWidth = nWidth;
        m_btnHear.SetExtent(cButtonExtent);
    }
    m_btnHear.AddEvent(GUIEVENT_ACTIVATE, this, (PFNGUIEVENT)&CPanelMessage::OnSelectButton);
    m_btnHear.AddEvent(GUIEVENT_SELECT, this, (PFNGUIEVENT)&CPanelMessage::OnSelectButton);
    m_btnHear.AddEvent(GUIEVENT_ACTIVE_ON, this, (PFNGUIEVENT)&CPanelMessage::OnEnter);
    m_btnHear.AddEvent(GUIEVENT_ACTIVE_OFF, this, (PFNGUIEVENT)&CPanelMessage::OnExit);
    m_btnBack.AddEvent(GUIEVENT_ACTIVATE, this, (PFNGUIEVENT)&CPanelMessage::OnBackButton);
    m_btnBack.AddEvent(GUIEVENT_SELECT, this, (PFNGUIEVENT)&CPanelMessage::OnBackButton);
    m_btnBack.AddEvent(GUIEVENT_ACTIVE_ON, this, (PFNGUIEVENT)&CPanelMessage::OnEnter);
    m_btnBack.AddEvent(GUIEVENT_ACTIVE_OFF, this, (PFNGUIEVENT)&CPanelMessage::OnExit);
    m_lbChoices.SetClickSelectItems(TRUE);
    m_lbChoices.SetActivateSelection(TRUE);
    AddEvent(GUIEVENT_UP, this, (PFNGUIEVENT)&CPanelMessage::OnListUp);
    AddEvent(GUIEVENT_DOWN, this, (PFNGUIEVENT)&CPanelMessage::OnListDown);
    AddEvent(GUIEVENT_PAGE_UP, this, (PFNGUIEVENT)&CPanelMessage::OnPageUp);
    AddEvent(GUIEVENT_PAGE_DOWN, this, (PFNGUIEVENT)&CPanelMessage::OnPageDown);
    AddEvent(GUIEVENT_BACK, this, (PFNGUIEVENT)&CPanelMessage::OnBackButton);
    AddEvent(GUIEVENT_MOUSE_MIDDLE_DOWN, this, (PFNGUIEVENT)&CPanelMessage::OnBackButton);
    CManagerWarriors* pWarriors = pManager->AsWarriorsManager();
    pWarriors->GetPanel(PANEL_HELP_BAR)->SetVisible(TRUE);
    InitControl(m_lblTitle, "LabelTitle", TRUE);
    InitControl(m_lbChoices, "lsChoices", TRUE);
    StopLoadFromLayout();
    CGuiPanel::SetActiveControl(&m_btnHear, FALSE);

    CCampaign* pCampaign = g_pAppBase->GetCampaign();
    int nStart = pCampaign->m_nConversationHistoryStart;
    lChoices.SetSize(pCampaign->m_aConversationHistory.GetSize());
    cExtent = m_lbChoices.m_cItemExtent;
    m_vHilightColor = ((CGuiButton*)m_lbChoices.GetProtoItem())->m_cText.m_cParams.m_vColor;
    for (int nMessage = 0; nMessage < pCampaign->m_aConversationHistory.GetSize(); nMessage++)
    {
        int nIndex = (nStart + nMessage) % CAMPAIGN_MAX_CONVERSATION_HISTORY;
        CGuiButton* pButton = GetButtonFromIndex(nIndex);
        pButton->AddEvent(GUIEVENT_SELECT_UP, this, (PFNGUIEVENT)&CPanelMessage::OnSelectButton);
        pButton->AddEvent(GUIEVENT_ACTIVATE, this, (PFNGUIEVENT)&CPanelMessage::OnSelectButton);
        pButton->AddEvent(GUIEVENT_ACTIVE_ON, this, (PFNGUIEVENT)&CPanelMessage::OnButtonEnter);
        pButton->AddEvent(GUIEVENT_ACTIVE_OFF, this, (PFNGUIEVENT)&CPanelMessage::OnButtonExit);
        pButton->SetUserData(nIndex);
        lChoices[nMessage] = pButton;
    }
    m_lbChoices.AddControls(lChoices, TRUE, FALSE, TRUE, TRUE);
    m_lbChoices.SetSelectedControl(lChoices.GetSize() - 1, FALSE);
    cExtent = m_cExtent;
    CGuiPanel::SetExtent(cExtent);
    m_pVOSoundBank = NULL;
}

// PC 0x0056B3D0
void CPanelMessage::OnEnter(CGuiControl* pControl, long nParam)
{
    if (pControl == &m_btnHear)
    {
        m_pManager->AsWarriorsManager()->SetHelpBarText(STRREF_HELP_HEAR);
    }
    else if (pControl == &m_btnBack)
    {
        m_pManager->AsWarriorsManager()->SetHelpBarText(STRREF_HELP_BACK);
    }
    else
    {
        m_pManager->AsWarriorsManager()->SetHelpBarText(STRREF_HELP_MESSAGE);
    }
}

void CPanelMessage::OnExit(CGuiControl* pControl, long nParam)
{
    m_pManager->AsWarriorsManager()->SetHelpBarText(STRREF_HELP_MESSAGE);
}

// PC 0x0056B430
void CPanelMessage::OnPageUp(CGuiControl* pControl, long nParam)
{
    m_bPassInputToControl = FALSE;
    m_lbChoices.HandleInputEvent(GUIEVENT_PAGE_UP, nParam);
}

// PC 0x0056B450
void CPanelMessage::OnPageDown(CGuiControl* pControl, long nParam)
{
    m_bPassInputToControl = FALSE;
    m_lbChoices.HandleInputEvent(GUIEVENT_PAGE_DOWN, nParam);
}

// PC 0x0056B470
void CPanelMessage::OnBackButton(CGuiControl* pControl, long nParam)
{
    if (IsAnalogPressed(nParam) || nParam > 0)
    {
        g_pAppBase->GetGuiManager()->HideMessagePanel();
    }
}

// One body with CPanelMinigame::OnListUp in the image.
void CPanelMessage::OnListUp(CGuiControl* pControl, long nParam)
{
    if (m_pActiveControl != &m_lbChoices)
    {
        m_lbChoices.HandleInputEvent(GUIEVENT_UP, nParam);
    }
}

// One body with CPanelMinigame::OnListDown in the image.
void CPanelMessage::OnListDown(CGuiControl* pControl, long nParam)
{
    if (m_pActiveControl != &m_lbChoices)
    {
        m_lbChoices.HandleInputEvent(GUIEVENT_DOWN, nParam);
    }
}

// PC 0x0056B4B0
CPanelMessage::~CPanelMessage()
{
    m_cSoundCue.Stop(TRUE);
    g_pExoSound->UnacquireVOSoundBank(&m_pVOSoundBank);
}

// PC 0x0056B5B0
CGuiButton* CPanelMessage::GetButtonFromIndex(int nIndex)
{
    CExoString sSpeaker;
    CExoString sText;
    CGuiButton* pProto = (CGuiButton*)m_lbChoices.GetProtoItem();
    CGuiExtent cExtent = m_lbChoices.m_cItemExtent;
    CCampaign* pCampaign = g_pAppBase->GetCampaign();
    sSpeaker = pCampaign->m_aConversationHistory[nIndex]->m_lsSpeaker.GetString(g_pAppBase->m_pCampaign->GetPlayerCreature()->GetGender());
    sText = pCampaign->m_aConversationHistory[nIndex]->m_lsText.GetString(g_pAppBase->m_pCampaign->GetPlayerCreature()->GetGender());

    CWarTlkTable* pTlkTable = g_pAppBase->GetTlkTable();
    pTlkTable->m_pObject = g_pAppBase->GetCampaign()->GetPlayerCreature();
    pTlkTable->m_currentGender = pTlkTable->GetObjectGender();
    pTlkTable->m_bUseObject = TRUE;
    pTlkTable->m_bRemoveActions = 0;
    pTlkTable->ParseStrInternal(sText);

    CGuiButton* pButton = new CGuiButton;
    pButton->Initialize(cExtent, pProto);
    if (pCampaign->m_aConversationHistory[nIndex]->m_lsSpeaker.IsEmpty())
    {
        pButton->m_cText.m_cParams.SetText(sText);
        pButton->m_cText.m_cParams.SetColor(Vector(0.5f, 0.5f, 0.91f));
    }
    else
    {
        pButton->m_cText.m_cParams.SetText(sSpeaker + ": " + sText);
        pButton->m_cText.m_cParams.SetColor(Vector(0.91f, 0.91f, 0.91f));
    }
    cExtent.m_nHeight = pButton->m_cText.GetIdealHeight(-1);
    pButton->SetExtent(cExtent);
    return pButton;
}

// PC 0x0056B8F0
void CPanelMessage::OnSelectButton(CGuiControl* pControl, long nParam)
{
    if (IsAnalogPressed(nParam) || nParam > 0)
    {
        CExoArrayList<CConversationHistoryElement*>& lHistory = g_pAppBase->GetCampaign()->m_aConversationHistory;
        int nIndex = m_lbChoices.GetSelectedControl()->GetUserData();
        CExoString sVoiceOver;
        if (lHistory[nIndex]->m_cSoundBank.IsValid())
        {
            m_cSoundCue.Stop(TRUE);
            g_pExoSound->UnacquireVOSoundBank(&m_pVOSoundBank);
            sVoiceOver = lHistory[nIndex]->m_lsText.GetSound(g_pAppBase->GetCampaign()->GetPlayerCreature()->GetGender());
            if (!sVoiceOver.IsEmpty())
            {
                g_pExoSound->AcquireVOSoundBank(lHistory[nIndex]->m_cSoundBank.GetResRefStr(), &m_pVOSoundBank);
                g_pExoSound->PlayVOCue(m_pVOSoundBank, &m_cSoundCue, sVoiceOver);
            }
        }
    }
}

// PC 0x0056BAC0
void CPanelMessage::OnButtonEnter(CGuiControl* pControl, long nParam)
{
    if (pControl)
    {
        CGuiButton* pButton = pControl->AsButton();
        if (pButton)
        {
            pButton->m_cText.m_cParams.SetColor(m_vHilightColor);
            CExoArrayList<CConversationHistoryElement*>& lHistory = g_pAppBase->GetCampaign()->m_aConversationHistory;
            int nIndex = pButton->GetUserData();
            float fAlpha = MESSAGE_NO_VOICE_ALPHA;
            if (lHistory[nIndex]->m_cSoundBank.IsValid())
            {
                CExoString sVoiceOver = lHistory[nIndex]->m_lsText.GetSound(g_pAppBase->GetCampaign()->GetPlayerCreature()->GetGender());
                if (!sVoiceOver.IsEmpty())
                {
                    fAlpha = 1.0f;
                }
            }
            m_btnHear.m_cText.m_cParams.m_fAlpha = fAlpha;
            m_lblHearIcon.m_cBorder.m_cParams.SetAlpha(fAlpha);
            m_lblHearText.m_cText.m_cParams.m_fAlpha = fAlpha;
        }
    }
}

// PC 0x0056BBC0
void CPanelMessage::OnButtonExit(CGuiControl* pControl, long nParam)
{
    if (pControl)
    {
        CGuiButton* pButton = pControl->AsButton();
        if (pButton)
        {
            CExoArrayList<CConversationHistoryElement*>& lHistory = g_pAppBase->GetCampaign()->m_aConversationHistory;
            if (lHistory[pButton->GetUserData()]->m_lsSpeaker.IsEmpty())
            {
                pButton->m_cText.m_cParams.SetColor(Vector(0.5f, 0.5f, 0.91f));
            }
            else
            {
                pButton->m_cText.m_cParams.SetColor(Vector(0.91f, 0.91f, 0.91f));
            }
        }
    }
}

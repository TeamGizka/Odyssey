#define SWGUIINGAME_SOURCE
#include "appmanager.h"
class CSWGuiControl;
template CExoArrayList<CSWGuiControl*>::CExoArrayList(int);
#include "swguiingame.h"
#include "exotlktable.h"

template void CExoArrayList<CSWGuiControl*>::Allocate(int);


#include "swgui.h"
#include "clientexoapp.h"
#include "serverexoapp.h"
#include "partytables.h"
#include "nwsitem.h"
#include "nwcjournal.h"
#include "guiingame.h"
#include "gameobjectarray.h"
#include "clientexoappinternal.h"
#include "nwccreature.h"
#include "swguisaveload.h"
#include "nwscript.h"
#include "nwscreaturestats.h"
#include "nwsvartable.h"
#include "swparty.h"
#include "nwtlktable.h"
#include "nwseffect.h"
#include "nwseffectlist.h"
#include "swguiingame.inl"

#define SWGUIINGAME_DEBUG 0

// Dead code: not in the PC executable
void CSWGuiMessageBox::OnDeath(CSWGuiControl* pControl)
{
    g_pAppManager->GetClientExoApp()->SetEndGamePending(TRUE, 0.0f, TRUE);
}
static inline void SetBorderFillImage(CSWGuiBorderParams& cParams, const CResRef& cImage, BOOL bTile)
{
    cParams.SetFillImage(cImage, bTile);
}

// Dead code: not in the PC executable
void CSWGuiMessageBox::DisplayDeathMessage()
{
#ifndef _XBOX
    if (SWGUIINGAME_DEBUG)
    {
        CSWGuiProgressBarReveal cBar;
        CSWGuiCharButton cButton;
    }
#endif
    SetAllowCancel(FALSE);
    SetMessage(42351);
    m_pCallbackObject = this;
    m_pCallback = (CSWGuiHandler)&CSWGuiMessageBox::OnDeath;
    m_pCallbackControl = NULL;
    m_pManager->AddPanel(this, SWGUI_PANEL_FLAG_PUSH_MODAL, TRUE);
}

// Dead code: not in the PC executable
void CSWGuiInGameMessages::ToggleMessages()
{
    if (m_lbMessages.m_bVisible)
        ShowDialogMessages();
    else
        ShowFeedbackMessages();
}

#ifdef _XBOX

CSWGuiControllerLossBox::CSWGuiControllerLossBox(CSWGuiManager* pManager)  // Xbox 0x0004D140
    : CSWGuiMessageBox(pManager)
{
}
#endif

#ifdef _XBOX

#include "LaunchData.h"
#include "clientoptions.h"
#include "exoinput.h"
#include "clientexoappinternal.h"
void ExoXboxLaunch(KOTOR_LAUNCH_DATA* pParams, const char* pszModuleName);

void CSWGuiMessageBox::OnLoadError(CSWGuiControl* pControl)  // Xbox 0x0004D1A0
{
    KOTOR_LAUNCH_DATA cParams;
    cParams.m_nModuleTrans = KOTOR_LAUNCH_DATA::MODULETRANS_NONE;
    cParams.m_nAutoCalInfo = g_pExoInput->GetAutoCalInfo();
    cParams.m_nPortBinding = g_pExoInput->GetPortBinding();
    cParams.m_bRenderQA = RenderQA;

    KOTOR_LAUNCH_OPTIONS_DATA cOptionsData;
    g_pAppManager->GetClientExoApp()->GetClientOptions()->GetOptionsData(&cOptionsData);
    cParams.SetOptionsData(cOptionsData);
    ExoXboxLaunch(&cParams, NULL);
}

void CSWGuiMessageBox::DisplayLoadError(unsigned long nStrRef)  // Xbox 0x0004D260
{
    SetAllowCancel(FALSE);
    SetMessage(nStrRef);
    g_pExoInput->SetActive(FALSE);
    m_pCallbackObject = this;
    m_pCallback = (CSWGuiHandler)&CSWGuiMessageBox::OnLoadError;
    m_pCallbackControl = NULL;
}
#endif
// PC 0x006753C0
inline void CSWGuiMainInterfaceChar::SetHealth(int nCurHealth, int nMaxHealth, BOOL bAlive)
{
    m_aBars[0].SetMaxValue(nMaxHealth);
    m_aBars[0].SetCurValue(nCurHealth);
#ifdef _XBOX
    m_aBars[0].m_cFill.m_cParams.m_vColor = bAlive ? CGuiInGame::COLOR_GREEN
                                                             : CGuiInGame::COLOR_RED;
#else
    m_aBars[0].m_cFill.m_cParams.SetColor(bAlive ? CGuiInGame::COLOR_GREEN
                                                      : CGuiInGame::COLOR_RED);
    m_nMaxHealth = nMaxHealth;
    m_nCurHealth = nCurHealth;
    m_bToolTipDirty = TRUE;
#endif
}
// PC 0x00675430 GOG 0x006751D0
void CSWGuiInGameMenu::OnShoulderLeft(CSWGuiControl* pControl)
{
    if (pControl->m_bSelected)
    {
        g_pAppManager->GetClientExoApp()->GetInGameGui()->PrevSWInGameGui();
    }
}
// PC 0x00675460 GOG 0x00675200
void CSWGuiInGameMenu::OnShoulderRight(CSWGuiControl* pControl)
{
    if (pControl->m_bSelected)
    {
        g_pAppManager->GetClientExoApp()->GetInGameGui()->NextSWInGameGui();
    }
}
// PC 0x00676AD0 GOG 0x00676870 Xbox 0x00049FB0
void CSWGuiInGameMenu::SetActiveControlID(int nControl, BOOL bActive)
{
    if (nControl >= 0 && nControl < m_lControls.num)
        SetActiveControl(m_lControls[nControl], bActive);
}
// PC 0x00676B00 GOG 0x006768A0 Xbox 0x0004A0D0
void CSWGuiInGameMenu::Draw(float fElapsed)
{
    CSWCCreature* pCreature;
    if (m_nTopMenuOverrideCharacter != -1)
    {
        CServerExoApp* pServerExoApp = g_pAppManager->GetServerExoApp();
        CClientExoApp* pClient = g_pAppManager->GetClientExoApp();
        pCreature = pClient->GetCreatureByGameObjectID(pClient->ServerToClientObjectId(
            pServerExoApp->GetPartyTable()->GetNPCObject(m_nTopMenuOverrideCharacter, FALSE, TRUE)));
        if (pCreature == NULL)
        {
            return;
        }
    }
    else
    {
        pCreature = g_pAppManager->GetClientExoApp()->GetSWParty()->GetCharacter(0);
    }
    CSWSCreature* pServer = pCreature->GetServerCreature();
    CSWSCreatureStats* pStats = pServer->GetStats();
    m_cChar1.SetPortrait(pCreature->GetPortrait(TRUE));
    int nPoisonState = pServer->m_nPoisonState;
    m_cChar1.SetHealth(pServer->GetCurrentHitPoints(), pServer->GetMaxHitPoints(), nPoisonState);
#ifdef _XBOX
    int nCurForce = pStats->m_nCurrentForcePoints + (unsigned short)pStats->m_nTemporaryForcePoints;
    m_cChar1.SetForce((short)nCurForce, pServer->GetMaxForcePoints());
#else
    int nMaxForce = pServer->GetMaxForcePoints();
    m_cChar1.SetForce(pStats->GetCurrentForcePoints(), nMaxForce);
#endif
    int nState = 0;
    int nBuffCount = 0;
    int nDebuffCount = 0;
    if (pServer->GetDead() || pServer->GetDeadTemp())
    {
        nState = CSWGuiMainInterfaceChar::PORTRAIT_DEAD;
    }
    else if (pServer->GetStats()->CanLevelUp())
    {
        nState = CSWGuiMainInterfaceChar::PORTRAIT_LEVEL_UP;
    }
    else if (pServer->IsDebilitated(FALSE))
    {
        nState = CSWGuiMainInterfaceChar::PORTRAIT_DEBILITATED;
    }
    else
    {
#ifdef _XBOX
        int nEffectCount = pServer->GetEffectIconCount();
        for (int nIcon = 0; nIcon < nEffectCount; nIcon++)
        {
            if (pServer->m_lstEffectIcons[nIcon]->m_bGood)
                nBuffCount++;
            else
                nDebuffCount++;
        }
#else
        int nIcon = 0;
        int nEffectCount = pServer->GetEffectIconCount();
        if (nEffectCount > 0)
        {
            do
            {
                if (pServer->m_lstEffectIcons.element[nIcon]->m_bGood)
                    nBuffCount++;
                else
                    nDebuffCount++;
                nIcon++;
            } while (nIcon < nEffectCount);
        }
#endif
    }
    CExoString sName = pCreature->GetName();
    int nTag = sName.Find('<');
    int nToken = sName.Find('{');
    if (nTag != -1 || nToken != -1)
    {
        g_pSWTlkTable->ParseStr(sName, pCreature, 0, 1);
    }
    m_lblCharName.m_cText.m_cParams.SetText(sName);
    if (pStats->GetNumClasses() == 1)
    {
        unsigned long nStrRef = g_pRules->m_lstClasses[pStats->GetClass(0)].m_nNameStrRef;
        m_lblTopClass1.m_cText.m_cParams.SetText(
            g_pAppManager->GetClientExoApp()->GetGUIString(nStrRef));
        m_lblTopClass1Level.m_cText.m_cParams.SetText(pStats->GetClassLevel(0, FALSE));
        m_lblTopClass2.m_cText.m_cParams.SetText("");
        m_lblTopClass2Level.m_cText.m_cParams.SetText("");
    }
    else
    {
        unsigned long nStrRef = g_pRules->m_lstClasses[pStats->GetClass(0)].m_nNameStrRef;
        m_lblTopClass1.m_cText.m_cParams.SetText(
            g_pAppManager->GetClientExoApp()->GetGUIString(nStrRef));
        m_lblTopClass1Level.m_cText.m_cParams.SetText(pStats->GetClassLevel(0, FALSE));
        nStrRef = g_pRules->m_lstClasses[pStats->GetClass(1)].m_nNameStrRef;
        m_lblTopClass2.m_cText.m_cParams.SetText(
            g_pAppManager->GetClientExoApp()->GetGUIString(nStrRef));
        m_lblTopClass2Level.m_cText.m_cParams.SetText(pStats->GetClassLevel(1, FALSE));
    }
#ifdef _XBOX
    m_cChar1.Show(1, nState, nBuffCount, nDebuffCount, 0);
#else
    m_cChar1.Show(TRUE, nState, nBuffCount, nDebuffCount);
#endif
    CSWGuiPanel::Draw(fElapsed);
    m_cChar1.DrawEffects(fElapsed, TRUE);
#ifndef _XBOX
    int nCharacters = g_pAppManager->GetClientExoApp()->GetSWParty()->GetNumCharacters();
    if (nCharacters == 1 || nCharacters == 0)
    {
        m_lblChar2.SetVisible(FALSE);
        m_lblBack2.SetVisible(FALSE);
        m_lblLevelUp2.SetVisible(FALSE);
        m_btnChange2.SetVisible(FALSE);
        m_lblChar3.SetVisible(FALSE);
        m_lblBack3.SetVisible(FALSE);
        m_lblLevelUp3.SetVisible(FALSE);
        m_btnChange3.SetVisible(FALSE);
    }
    else if (nCharacters == 2)
    {
        CSWCCreature* pMember = g_pAppManager->GetClientExoApp()->GetSWParty()->GetCharacter(1);
        CSWSCreature* pMemberServer = pMember->GetServerCreature();
        m_lblChar2.m_cBorder.m_cParams.SetFillImage(pMember->GetPortrait(TRUE));
        m_lblChar2.SetVisible(TRUE);
        m_lblBack2.SetVisible(TRUE);
        if (pMemberServer->GetStats()->CanLevelUp())
            m_lblLevelUp2.SetVisible(TRUE);
        else
            m_lblLevelUp2.SetVisible(FALSE);
        m_btnChange2.SetVisible(TRUE);
        m_lblChar3.SetVisible(FALSE);
        m_lblBack3.SetVisible(FALSE);
        m_lblLevelUp3.SetVisible(FALSE);
        m_btnChange3.SetVisible(FALSE);
    }
    else if (nCharacters == 3)
    {
        CSWCCreature* pMember = g_pAppManager->GetClientExoApp()->GetSWParty()->GetCharacter(1);
        CSWSCreature* pMemberServer = pMember->GetServerCreature();
        m_lblChar2.m_cBorder.m_cParams.SetFillImage(pMember->GetPortrait(TRUE));
        m_lblChar2.SetVisible(TRUE);
        m_lblBack2.SetVisible(TRUE);
        if (pMemberServer->GetStats()->CanLevelUp())
            m_lblLevelUp2.SetVisible(TRUE);
        else
            m_lblLevelUp2.SetVisible(FALSE);
        m_btnChange2.SetVisible(TRUE);
        pMember = g_pAppManager->GetClientExoApp()->GetSWParty()->GetCharacter(2);
        pMemberServer = pMember->GetServerCreature();
        m_lblChar3.m_cBorder.m_cParams.SetFillImage(pMember->GetPortrait(TRUE));
        m_lblChar3.SetVisible(TRUE);
        m_lblBack3.SetVisible(TRUE);
        if (pMemberServer->GetStats()->CanLevelUp())
            m_lblLevelUp3.SetVisible(TRUE);
        else
            m_lblLevelUp3.SetVisible(FALSE);
        m_btnChange3.SetVisible(TRUE);
    }
#endif
}
// PC 0x00675490 GOG 0x00675230 Xbox 0x0004A040
void CSWGuiInGameMenu::Update(float fElapsed)
{
    if (g_pAppManager->GetServerExoApp()->GetPartyTable()->GetPartyItems()->m_nNewItems > 0)
    {
        if (!m_LblhInv.m_cBorder.m_cParams.m_bPulsing)
            m_LblhInv.m_cBorder.m_cParams.SetPulsingAlpha(TRUE, FALSE, TRUE);
    }
    else
    {
        m_LblhInv.m_cBorder.m_cParams.SetPulsingAlpha(FALSE, FALSE, FALSE);
    }

    if (g_pAppManager->GetClientExoApp()->GetQuestJournal()->HasNewEntries())
    {
#ifdef _XBOX
        if (!m_LblhMap.m_cBorder.m_cParams.m_bPulsing)
            m_LblhMap.m_cBorder.m_cParams.SetPulsingAlpha(TRUE, 0, 1);
#else
        if (!m_LblhJou.m_cBorder.m_cParams.m_bPulsing)
            m_LblhJou.m_cBorder.m_cParams.SetPulsingAlpha(TRUE, FALSE, TRUE);
#endif
    }
    else
    {
#ifdef _XBOX
        m_LblhMap.m_cBorder.m_cParams.SetPulsingAlpha(FALSE, 0, 0);
#else
        m_LblhJou.m_cBorder.m_cParams.SetPulsingAlpha(FALSE, FALSE, FALSE);
#endif
    }
}
// PC 0x00675520 GOG 0x006752C0
void CSWGuiInGameMenu::OnEquipButtonPressed(CSWGuiControl* pControl)
{
    g_pAppManager->GetClientExoApp()->GetInGameGui()->SwitchToSWInGameGui(
        CGuiInGame::SCREEN_EQUIP);
}
// PC 0x0067C130 GOG 0x0067BF00 Xbox 0x0004EDC0
CSWGuiInGameMessages::CSWGuiInGameMessages(CSWGuiManager* pManager)

    : CSWGuiPanel(pManager)
{
    CSWGuiExtent cExtent;
    cExtent.m_nLeft = cExtent.m_nTop =
        cExtent.m_nWidth = cExtent.m_nHeight = 0;

#ifdef _XBOX
    StartLoadFromLayout("messages_x");
#else
    StartLoadFromLayout("messages_p");
#endif
    CSWGuiListBox* pMessages = &m_lbMessages;
    InitControl(*pMessages, "LB_MESSAGES", TRUE);
    InitControl(m_lblMessages, "LBL_MESSAGES", TRUE);
    InitControl(m_lbDialog, "LB_DIALOG", TRUE);
    InitControl(m_lbCombat, "LB_COMBAT", TRUE);
    InitControl(m_lbEffectsGood, "LB_EFFECTS_GOOD", TRUE);
    InitControl(m_lbEffectsBad, "LB_EFFECTS_BAD", TRUE);
    InitControl(m_lblEffectsGood, "LBL_EFFECTS_GOOD", TRUE);
    InitControl(m_lblEffectsBad, "LBL_EFFECTS_BAD", TRUE);
#ifdef _XBOX
    InitControl(m_lblStart, "LBL_START", TRUE);
    InitControl(m_lblExit, "LBL_EXIT", TRUE);
    InitControl(m_lblY, "LBL_Y", TRUE);
#else
    InitControl(m_btnExit, "BTN_EXIT", TRUE);
#endif
    InitControl(m_alblBar[0], "LBL_BAR1", TRUE);
    InitControl(m_alblBar[1], "LBL_BAR2", TRUE);
    InitControl(m_alblBar[2], "LBL_BAR3", TRUE);
    InitControl(m_alblBar[3], "LBL_BAR4", TRUE);
    InitControl(m_alblBar[4], "LBL_BAR5", TRUE);
    InitControl(m_alblBar[5], "LBL_BAR6", TRUE);
#ifdef _XBOX
    InitControl(m_lblBorder, "LBL_BORDER", TRUE);
    InitControl(m_lblRanalog, "LBL_RANALOG", TRUE);
    InitControl(m_lblFilter, "LBL_FILTER", TRUE);
    InitControl(m_lblDialog, "LBL_DIALOG", TRUE);
    InitControl(m_lblCombat, "LBL_COMBAT", TRUE);
    InitControl(m_lblEffects, "LBL_EFFECTS", TRUE);
    InitControl(m_lblFeedback, "LBL_FEEDBACK", TRUE);
    InitControl(m_lblX, "LBL_X", TRUE);
    InitControl(m_lblXText, "LBL_XTEXT", TRUE);
    StopLoadFromLayout();
    m_vTabColor = m_lblDialog.m_cText.m_cParams.m_vColor;
    m_lblRanalog.SetVisible(FALSE);
#else
    InitControl(m_btnDialog, "BTN_DIALOG", TRUE);
    InitControl(m_btnFeedback, "BTN_FEEDBACK", TRUE);
    InitControl(m_btnCombat, "BTN_COMBAT", TRUE);
    InitControl(m_btnEffects, "BTN_EFFECTS", TRUE);
    InitControl(m_lblFilter, "LBL_FILTER", TRUE);
    StopLoadFromLayout();
#endif

    CSWGuiLabelHilight* pProto =
        (CSWGuiLabelHilight*)m_lbMessages.m_pProtoItem;
    pProto->m_cHilite.m_cParams.m_vColor = CGuiInGame::COLOR_NEW_HIGHLIGHT;
    pProto->m_cHilite.m_cParams.SetPulsingAlpha(TRUE, TRUE, FALSE);
    m_pMessageLabels = new CSWGuiLabelHilight[64];
    for (unsigned int i = 0; i < 64; i++)
    {
        m_pMessageLabels[i].Initialize(cExtent, pProto);
    }

    pProto = (CSWGuiLabelHilight*)m_lbDialog.m_pProtoItem;
    pProto->m_cHilite.m_cParams.m_vColor = CGuiInGame::COLOR_NEW_HIGHLIGHT;
    pProto->m_cHilite.m_cParams.SetPulsingAlpha(TRUE, TRUE, FALSE);
    m_pDialogLabels = new CSWGuiLabelHilight[64];
    for (unsigned int j = 0; j < 64; j++)
    {
        m_pDialogLabels[j].Initialize(cExtent, pProto);
    }

    pProto->m_cHilite.m_cParams.m_vColor = CGuiInGame::COLOR_NEW_HIGHLIGHT;
    pProto->m_cHilite.m_cParams.SetPulsingAlpha(TRUE, TRUE, FALSE);
    m_pCombatLabels = new CSWGuiLabelHilight[64];
    for (unsigned int k = 0; k < 64; k++)
    {
        m_pCombatLabels[k].Initialize(cExtent, pProto);
    }

#ifdef _XBOX
    SetActiveControl(pMessages, FALSE);
#else
    CSWGuiButton* pExit = &m_btnExit;
    pExit->AddEvent(GUIEVENT_A_BUTTON, this,
                    (PFNGUIEVENT)&CSWGuiPanel::OnBButtonPressed);
    pExit->SetFocusable(FALSE);
    m_btnDialog.AddEvent(GUIEVENT_A_BUTTON, this,
                         (PFNGUIEVENT)&CSWGuiInGameMessages::ChangeMessageDisplay);
    m_btnDialog.m_nIndex = MESSAGE_DISPLAY_DIALOG;
    m_btnDialog.SetFocusable(FALSE);
    m_btnFeedback.AddEvent(GUIEVENT_A_BUTTON, this,
                           (PFNGUIEVENT)&CSWGuiInGameMessages::ChangeMessageDisplay);
    m_btnFeedback.m_nIndex = MESSAGE_DISPLAY_FEEDBACK;
    m_btnFeedback.SetFocusable(FALSE);
    m_btnCombat.AddEvent(GUIEVENT_A_BUTTON, this,
                         (PFNGUIEVENT)&CSWGuiInGameMessages::ChangeMessageDisplay);
    m_btnCombat.m_nIndex = MESSAGE_DISPLAY_COMBAT;
    m_btnCombat.SetFocusable(FALSE);
    m_btnEffects.AddEvent(GUIEVENT_A_BUTTON, this,
                          (PFNGUIEVENT)&CSWGuiInGameMessages::ChangeMessageDisplay);
    m_btnEffects.m_nIndex = MESSAGE_DISPLAY_EFFECTS;
    m_btnEffects.SetFocusable(FALSE);
    pMessages->SetSelectOnLeftClick(TRUE);
    m_lbDialog.SetSelectOnLeftClick(TRUE);
    m_lbCombat.SetSelectOnLeftClick(TRUE);
    SetActiveControl(pMessages, FALSE);
#endif
}
// PC 0x00677240 GOG 0x00676FE0 Xbox 0x0004BA10
CSWGuiInGameMessages::~CSWGuiInGameMessages()
{
    m_lbDialog.ClearItems();
    m_lbMessages.ClearItems();
    m_lbCombat.ClearItems();
    m_lbEffectsGood.ClearItems();
    m_lbEffectsBad.ClearItems();
    delete[] m_pDialogLabels;
    delete[] m_pMessageLabels;
    delete[] m_pCombatLabels;
}
// PC 0x00679F60 GOG 0x00679D30 Xbox 0x0004BE40
void CSWGuiInGameMessages::AddMessages(CGuiInGameMessage* pMessages, unsigned long nMessages)
{
    CExoArrayList<CSWGuiControl*> aControls;
    CSWGuiListBox* pList = &m_lbMessages;
    CSWGuiExtent& cItemExtent = pList->m_cItemExtent;
    int nWidth = cItemExtent.m_nWidth - 2 * pList->m_nPadding;
    CSWGuiExtent cExtent;
    cExtent.m_nLeft = 0;
    cExtent.m_nTop = 0;
    cExtent.m_nWidth = nWidth;
    cExtent.m_nHeight = INITIAL_MESSAGE_HEIGHT;
    aControls.SetSize(nMessages);
    for (unsigned long i = 0; i < nMessages; i++)
    {
        CExoString sMessage(pMessages[i].m_sMessage);
        int nToken = sMessage.Find('<');
        int nCustomToken = sMessage.Find('{');
#ifdef _XBOX
        if (nToken != -1 || nCustomToken != -1)
#else
        BOOL bHasToken = nToken != -1 || nCustomToken != -1;
        if (bHasToken)
#endif
        {
            g_pSWTlkTable->ParseStr(sMessage,
                g_pAppManager->GetClientExoApp()->GetSWParty()->GetPlayerCharacter(),
                0, 1);
            int nLength = sMessage.GetLength();
            while (sMessage[nLength - 1] == ' ')
            {
                sMessage = sMessage.SubString(0, sMessage.GetLength() - 1);
                nLength = sMessage.GetLength();
                if (nLength < 1)
                    break;
            }
        }
        m_pMessageLabels[i].m_cText.m_cParams.SetText(sMessage);
#ifndef _XBOX
        m_pMessageLabels[i].m_cText.m_cParams.ReSetFont();
#endif
        Vector vColor;
        switch (pMessages[i].m_nColor)
        {
        case CGuiInGameMessage::COLOR_RED:
            vColor = CGuiInGame::COLOR_RED;
            break;
        default:
            vColor = CGuiInGame::COLOR_NEW_TEXT;
            break;
        }
        m_pMessageLabels[i].m_cText.m_cParams.SetColor(vColor);
        m_pMessageLabels[i].SetExtent(cExtent);
        CSWGuiText* pText = &m_pMessageLabels[i].m_cText;
        cExtent.m_nHeight = pText->GetIdealHeight() +
            2 * m_pMessageLabels[i].m_cHilite.m_cParams.GetBorderDim();
        m_pMessageLabels[i].SetExtent(cExtent);
        m_pMessageLabels[i].SetActive(FALSE);
        aControls[i] = &m_pMessageLabels[i];
    }
    if (nMessages)
    {
        pList->AddControls(aControls, FALSE, FALSE, TRUE);
        pList->SetSelectedControl(nMessages - 1, FALSE);
    }
}
// PC 0x0067A280 GOG 0x0067A050 Xbox 0x0004C110
void CSWGuiInGameMessages::AddDialogMessages(CGuiInGameDialogMessage* pMessages,
                                            unsigned long nMessages)
{
    CExoArrayList<CSWGuiControl*> lControls;
    CSWGuiListBox* pList = &m_lbDialog;
    CSWGuiExtent cExtent(0, 0,
        pList->m_cItemExtent.m_nWidth - 2 * pList->m_nPadding, INITIAL_MESSAGE_HEIGHT);
    CExoString sSpeaker;
    lControls.SetSize(nMessages);
    for (unsigned long i = 0; i < nMessages; i++)
    {
        sSpeaker = pMessages[i].m_sSpeaker;
        int nToken = sSpeaker.Find('<');
        int nCustomToken = sSpeaker.Find('{');
        if (nToken != -1 || nCustomToken != -1)
        {
            g_pSWTlkTable->ParseStr(sSpeaker,
                g_pAppManager->GetClientExoApp()->GetSWParty()->GetPlayerCharacter(),
                0, 1);
            int nLength = sSpeaker.GetLength();
            while (sSpeaker[nLength - 1] == ' ')
            {
                sSpeaker = sSpeaker.SubString(0, sSpeaker.GetLength() - 1);
                nLength = sSpeaker.GetLength();
                if (nLength < 1)
                    break;
            }
        }
        if (sSpeaker.GetLength() > 0)
#ifdef _XBOX
        {
            CExoString sSeparator(": ");
            CSWGuiText* pText = &m_pDialogLabels[i].m_cText;
            pText->m_cParams.SetText(sSpeaker + sSeparator + pMessages[i].m_sMessage);
        }
#else
            m_pDialogLabels[i].m_cText.m_cParams.SetText(
                sSpeaker + ": " + pMessages[i].m_sMessage);
#endif
        else
            m_pDialogLabels[i].m_cText.m_cParams.SetText(pMessages[i].m_sMessage);
#ifndef _XBOX
        m_pDialogLabels[i].m_cText.m_cParams.ReSetFont();
#endif
        m_pDialogLabels[i].SetExtent(cExtent);
        CSWGuiText* pText = &m_pDialogLabels[i].m_cText;
        cExtent.m_nHeight = pText->GetIdealHeight() +
                           2 * m_pDialogLabels[i].m_cHilite.m_cParams.GetBorderDim();
        m_pDialogLabels[i].SetExtent(cExtent);
        m_pDialogLabels[i].SetActive(FALSE);
        lControls[i] = &m_pDialogLabels[i];
    }
    if (nMessages != 0)
    {
        pList->AddControls(lControls, FALSE, FALSE, TRUE);
        pList->SetSelectedControl(nMessages - 1, FALSE);
    }
}
// PC 0x0067A630 GOG 0x0067A400 Xbox 0x0004C440
void CSWGuiInGameMessages::AddCombatMessages(CGuiInGameMessage* pMessages, unsigned long nMessages)
{
    CExoArrayList<CSWGuiControl*> aControls;
    CSWGuiListBox* pList = &m_lbCombat;
    int nWidth = pList->m_cItemExtent.m_nWidth - 2 * pList->m_nPadding;
    CSWGuiExtent cExtent;
    cExtent.m_nLeft = 0;
    cExtent.m_nTop = 0;
    cExtent.m_nWidth = nWidth;
    cExtent.m_nHeight = INITIAL_MESSAGE_HEIGHT;
    aControls.SetSize(nMessages);
    for (unsigned long i = 0; i < nMessages; i++)
    {
        CExoString sMessage(pMessages[i].m_sMessage);
        int nToken = sMessage.Find('<');
        int nCustomToken = sMessage.Find('{');
        if (nToken != -1 || nCustomToken != -1)
        {
            g_pSWTlkTable->ParseStr(sMessage,
#ifdef _XBOX
                (CGameObject*)g_pAppManager->GetClientExoApp()->GetSWParty()->GetPlayerCharacter(),
#else
                (CGameObject*)g_pAppManager->m_pClientExoApp->GetSWParty()->GetPlayerCharacter(),
#endif
                0, 1);
            int nLength = sMessage.GetLength();
            while (sMessage[nLength - 1] == ' ')
            {
                sMessage = sMessage.SubString(0, sMessage.GetLength() - 1);
                nLength = sMessage.GetLength();
                if (nLength < 1)
                    break;
            }
        }
        m_pCombatLabels[i].SetExtent(cExtent);
        m_pCombatLabels[i].m_cText.m_cParams.SetText(sMessage);
#ifndef _XBOX
        m_pCombatLabels[i].m_cText.m_cParams.ReSetFont();
#endif
        Vector vColor;
        switch (pMessages[i].m_nColor)
        {
        case CGuiInGameMessage::COLOR_RED:
            vColor = CGuiInGame::COLOR_RED;
            break;
        default:
            vColor = CGuiInGame::COLOR_NEW_TEXT;
            break;
        }
        m_pCombatLabels[i].m_cText.m_cParams.SetColor(vColor);
        m_pCombatLabels[i].SetExtent(cExtent);
        CSWGuiText* pText = &m_pCombatLabels[i].m_cText;
        cExtent.m_nHeight = pText->GetIdealHeight() +
            2 * m_pCombatLabels[i].m_cHilite.m_cParams.GetBorderDim();
        m_pCombatLabels[i].SetExtent(cExtent);
        m_pCombatLabels[i].SetActive(FALSE);
        aControls[i] = &m_pCombatLabels[i];
    }
    if (nMessages)
    {
        pList->AddControls(aControls, FALSE, FALSE, TRUE);
        pList->SetSelectedControl(nMessages - 1, FALSE);
    }
}
// PC 0x0067A960 GOG 0x0067A730 Xbox 0x0004F920
void CSWGuiInGameMessages::ShowEffects()
{
    m_lbMessages.SetVisible(FALSE);
    m_lbDialog.SetVisible(FALSE);
    CSWGuiListBox* pGood = &m_lbEffectsGood;
    pGood->SetVisible(TRUE);
    CSWGuiListBox* pBad = &m_lbEffectsBad;
    pBad->SetVisible(TRUE);
    m_lbCombat.SetVisible(FALSE);
    m_lblEffectsGood.SetVisible(TRUE);
    m_lblEffectsBad.SetVisible(TRUE);

#ifdef _XBOX
    CSWGuiTextParams* pParams = &m_lblFeedback.m_cText.m_cParams;
    pParams->SetColor(CGuiInGame::COLOR_NEW_TEXT);
    pParams->m_bPulsing = 0;
    pParams = &m_lblDialog.m_cText.m_cParams;
    pParams->SetColor(CGuiInGame::COLOR_NEW_TEXT);
    pParams->m_bPulsing = 0;
    pParams = &m_lblCombat.m_cText.m_cParams;
    pParams->SetColor(CGuiInGame::COLOR_NEW_TEXT);
    pParams->m_bPulsing = 0;
    pParams = &m_lblEffects.m_cText.m_cParams;
    pParams->SetColor(CGuiInGame::COLOR_NEW_HIGHLIGHT);
    pParams->m_bPulsing = 1;
#else
    m_btnDialog.m_cText.m_cParams.SetDefaultColor(CGuiInGame::COLOR_NEW_TEXT);
    m_btnFeedback.m_cText.m_cParams.SetDefaultColor(CGuiInGame::COLOR_NEW_TEXT);
    m_btnCombat.m_cText.m_cParams.SetDefaultColor(CGuiInGame::COLOR_NEW_TEXT);
    m_btnEffects.m_cText.m_cParams.SetDefaultColor(CGuiInGame::COLOR_NEW_HIGHLIGHT);
#endif
    pGood->ClearItems();
    pBad->ClearItems();
    CSWCCreature* pCreature = g_pAppManager->GetClientExoApp()->GetSWParty()->GetCharacter(0);
    if (pCreature == NULL)
        return;
    CSWSCreature* pServerCreature = pCreature->GetServerCreature();
    if (pServerCreature == NULL)
        return;
    CExoArrayList<CSWGuiControl*> aGood;
    CExoArrayList<CSWGuiControl*> aBad;
    CSWGuiLabelHilight* pGoodProto = (CSWGuiLabelHilight*)m_lbEffectsGood.m_pProtoItem;
    CSWGuiExtent cGoodExtent(0, 0,
        pGood->m_cItemExtent.m_nWidth - 2 * pGood->m_nPadding, 10);
    CSWGuiLabelHilight* pBadProto = (CSWGuiLabelHilight*)m_lbEffectsBad.m_pProtoItem;
    CSWGuiExtent cBadExtent(0, 0,
        pBad->m_cItemExtent.m_nWidth - 2 * pBad->m_nPadding, 10);

    CExoString sName;
    for (int i = 0; i < pServerCreature->GetEffectIconCount(); i++)
    {
        CEffectIconObject* pIcon = pServerCreature->GetEffectIcons()->element[i];

        unsigned long nStrRef = pIcon->m_nStrRef;
        if (nStrRef >= 1)
        {
            sName = g_pTlkTable->GetSimpleString(nStrRef);

            CSWGuiLabelHilight* pLabel = new CSWGuiLabelHilight();
            if (pIcon->m_bGood)
            {
                pLabel->Initialize(cGoodExtent, pGoodProto);
                pLabel->m_cText.m_cParams.SetText(sName);
                pLabel->m_cText.m_cParams.SetColor(CGuiInGame::COLOR_NEW_TEXT);
                CSWGuiText* pText = &pLabel->m_cText;
                cGoodExtent.m_nHeight = pText->GetIdealHeight() +
                    2 * pLabel->m_cHilite.m_cParams.GetBorderDim();
                pLabel->SetExtent(cGoodExtent);
                pLabel->SetActive(FALSE);
                aGood.Add(pLabel);
            }
            else
            {
                pLabel->Initialize(cBadExtent, pBadProto);
                pLabel->m_cText.m_cParams.SetText(sName);
                pLabel->m_cText.m_cParams.SetColor(CGuiInGame::COLOR_NEW_TEXT);
                CSWGuiText* pText = &pLabel->m_cText;
                cBadExtent.m_nHeight = pText->GetIdealHeight() +
                    2 * pLabel->m_cHilite.m_cParams.GetBorderDim();
                pLabel->SetExtent(cBadExtent);
                pLabel->SetActive(FALSE);
                aBad.Add(pLabel);
            }
        }
    }
    if (aGood.num > 0)
    {
        pGood->AddControls(aGood, TRUE, TRUE, TRUE);
        pGood->SetSelectedControl(0, FALSE);
    }
    if (aBad.num > 0)
    {
        pBad->AddControls(aBad, TRUE, TRUE, TRUE);
        pBad->SetSelectedControl(0, FALSE);
    }
    g_pAppManager->GetClientExoApp()->GetInGameGui()->m_nMessageType =
        CGuiInGame::MESSAGE_TYPE_EFFECTS;
}
// PC 0x00677430 GOG 0x006771D0 Xbox 0x0004C720
CSWGuiMessageBox::CSWGuiMessageBox(CSWGuiManager* pManager)
    : CSWGuiPanel(pManager)
{
    m_bAllowCancel = 1;
    m_bShowButtons = 1;
    m_bHideButtons = 0;
    m_bHasIcon = 0;
    m_nStyle = 0;
#ifdef _XBOX
    StartLoadFromLayout("confirm_x");
    InitControl(m_lblA, "LBL_A", TRUE);
    InitControl(m_lblB, "LBL_B", TRUE);
    InitControl(m_lblOk, "LBL_OK", TRUE);
    InitControl(m_lblCancel, "LBL_CANCEL", TRUE);
    InitControl(m_lblRAnalog, "LBL_RANALOG", TRUE);
    InitControl(m_lbMessage, "LB_MESSAGE", TRUE);
    StopLoadFromLayout();
#else
    StartLoadFromLayout("confirm_p");
    CSWGuiButton* pOk = &m_btnOk;
    InitControl(*pOk, "BTN_OK", TRUE);
    InitControl(m_btnCancel, "BTN_CANCEL", TRUE);
    InitControl(m_lbMessage, "LB_MESSAGE", TRUE);
    StopLoadFromLayout();
    pOk->AddEvent(GUIEVENT_A_BUTTON, this,
                  (CSWGuiHandler)&CSWGuiMessageBox::OnOkButtonPressed);
    m_btnCancel.AddEvent(GUIEVENT_A_BUTTON, this,
                         (CSWGuiHandler)&CSWGuiMessageBox::OnCancelButtonPressed);
#endif
    m_lbMessage.m_nSelectSound = CSWGuiManager::GUISOUND_ENTERED_DEFAULT;
    m_lblIcon.SetExtent(CSWGuiExtent(0, 10, 32, 32));
    CSWGuiLabel* pIcon = &m_lblIcon;
    pIcon->SetVisible(FALSE);
    AddControl(pIcon);
    CSWGuiLabel* pProto = (CSWGuiLabel*)m_lbMessage.m_pProtoItem;
    if (pProto)
        m_lblMessage.Initialize(pProto->m_cExtent, pProto, 1.0f);
    CenterPanel();
    m_cPanelExtent = m_cExtent;
    m_cMessageExtent = m_lbMessage.m_cExtent;
#ifdef _XBOX
    m_nLblABottomOffset = m_cExtent.m_nHeight - m_lblA.m_cExtent.m_nTop;
    m_nLblBBottomOffset = m_cExtent.m_nHeight - m_lblB.m_cExtent.m_nTop;
    m_nLblRAnalogRightOffset = m_cExtent.m_nWidth - m_lblRAnalog.m_cExtent.m_nLeft;
#endif
    m_bAccepted = 0;
    m_pCallback = 0;
    m_pCallbackObject = NULL;
    m_pCallbackControl = NULL;
    m_nPreviousInputClass = INPUT_CLASS_GAME;
#ifndef _XBOX
    m_bFocusOk = FALSE;
#endif
    m_bPausedGame = FALSE;
    m_nOpenSound = 15;
}
// PC 0x00675540 GOG 0x006752E0
void CSWGuiInGameMenu::OnInvButtonPressed(CSWGuiControl* pControl)
{
    g_pAppManager->GetClientExoApp()->GetInGameGui()->SwitchToSWInGameGui(
        CGuiInGame::SCREEN_INVENTORY);
}
// PC 0x00677700 GOG 0x006774A0 Xbox 0x0004CC70
CSWGuiMessageBox::CSWGuiMessageBox(CSWGuiManager* pManager, int nStyle)
    : CSWGuiPanel(pManager)
{
    if (nStyle == 0)
    {
        CSWGuiMessageBox::CSWGuiMessageBox(pManager);
        return;
    }
    m_bAllowCancel = 1;
    m_bShowButtons = 1;
    m_bHideButtons = 0;
    m_bHasIcon = 0;
    m_nStyle = nStyle;
#ifdef _XBOX
    StartLoadFromLayout("datapad_x");
    SetBorderFillImage(m_pBorder->m_cParams, "", FALSE);
    InitControl(m_lblA, "LBL_A", TRUE);
    InitControl(m_lblOk, "LBL_OK", TRUE);
    InitControl(m_lblB, "LBL_B", TRUE);
    InitControl(m_lblCancel, "LBL_CANCEL", TRUE);
    InitControl(m_lblRAnalog, "LBL_RANALOG", TRUE);
    InitControl(m_lbMessage, "LB_MESSAGE", TRUE);
    StopLoadFromLayout();
    m_lbMessage.m_nSelectSound = CSWGuiManager::GUISOUND_ENTERED_DEFAULT;
    m_lblIcon.SetExtent(CSWGuiExtent(0, 10, 32, 32));
    CSWGuiLabel* pIcon = &m_lblIcon;
#else
    StartLoadFromLayout("datapad_p");
    SetBorderFillImage(m_pBorder->m_cParams, "", FALSE);
    InitControl(m_btnOk, "BTN_OK", TRUE);
    InitControl(m_btnCancel, "BTN_CANCEL", TRUE);
    InitControl(m_lbMessage, "LB_MESSAGE", TRUE);
    StopLoadFromLayout();
    m_lbMessage.m_nSelectSound = CSWGuiManager::GUISOUND_ENTERED_DEFAULT;
    m_btnOk.AddEvent(GUIEVENT_A_BUTTON, this,
                     (CSWGuiHandler)&CSWGuiMessageBox::OnOkButtonPressed);
    m_btnCancel.AddEvent(GUIEVENT_A_BUTTON, this,
                         (CSWGuiHandler)&CSWGuiMessageBox::OnCancelButtonPressed);
    CSWGuiLabel* pIcon = &m_lblIcon;
    pIcon->SetExtent(CSWGuiExtent(0, 10, 32, 32));
#endif
    pIcon->SetVisible(FALSE);
    AddControl(pIcon);
    CSWGuiLabel* pProto = (CSWGuiLabel*)m_lbMessage.m_pProtoItem;
    if (pProto)
        m_lblMessage.Initialize(pProto->m_cExtent, pProto, 1.0f);
    CenterPanel();
    m_cPanelExtent = m_cExtent;
    m_cMessageExtent = m_lbMessage.m_cExtent;
#ifdef _XBOX
    m_nLblABottomOffset = m_cExtent.m_nHeight - m_lblA.m_cExtent.m_nTop;
    m_nLblBBottomOffset = m_cExtent.m_nHeight - m_lblB.m_cExtent.m_nTop;
    m_nLblRAnalogRightOffset = m_cExtent.m_nWidth - m_lblRAnalog.m_cExtent.m_nLeft;
#endif
    m_bAccepted = 0;
    m_pCallback = 0;
    m_pCallbackObject = NULL;
    m_pCallbackControl = NULL;
    m_nPreviousInputClass = INPUT_CLASS_GAME;
    m_nOpenSound = 15;
#ifndef _XBOX
    m_bFocusOk = FALSE;
#endif
}
// PC 0x00675560 GOG 0x00675300
void CSWGuiInGameMenu::OnCharButtonPressed(CSWGuiControl* pControl)
{
    g_pAppManager->GetClientExoApp()->GetInGameGui()->SwitchToSWInGameGui(
        CGuiInGame::SCREEN_CHARACTER);
}
// PC 0x00677A20 GOG 0x006777C0 Xbox 0x0004D080
void CSWGuiMessageBox::SetAllowCancel(BOOL bAllowCancel)
{
    m_bAllowCancel = bAllowCancel;
    m_nOpenSound = bAllowCancel ? 15 : 2;
    UpdateControls();
}
// PC 0x00677A50 GOG 0x006777F0 Xbox 0x0004D0B0
void CSWGuiMessageBox::SetIcon(const CResRef& cIcon)
{
    if (cIcon.IsValid())
    {
        m_bHasIcon = 1;
        m_lblIcon.m_cBorder.m_cParams.SetFillImage(cIcon, FALSE);
        UpdateControls();
    }
    else
    {
        m_bHasIcon = 0;
        UpdateControls();
    }
}
// PC 0x00675580 GOG 0x00675320
void CSWGuiInGameMenu::OnMapButtonPressed(CSWGuiControl* pControl)
{
    g_pAppManager->GetClientExoApp()->GetInGameGui()->SwitchToSWInGameGui(
        CGuiInGame::SCREEN_MAP);
}
// PC 0x006755A0 GOG 0x00675340
void CSWGuiInGameMenu::OnAbiButtonPressed(CSWGuiControl* pControl)
{
    g_pAppManager->GetClientExoApp()->GetInGameGui()->SwitchToSWInGameGui(
        CGuiInGame::SCREEN_ABILITIES);
}
// PC 0x0067AD90 GOG 0x0067AB60 Xbox 0x0004D100
void CSWGuiMessageBox::SetMessage(CExoString sMessage)
{
    g_pTlkTable->ParseStr(sMessage);
    m_lblMessage.m_cText.m_cParams.SetText(sMessage);
#ifndef _XBOX
    m_lblMessage.m_cText.m_cParams.ReSetFont();
#endif
    FixMessageLabel();
}
// PC 0x006755C0 GOG 0x00675360
void CSWGuiInGameMenu::OnJouButtonPressed(CSWGuiControl* pControl)
{
    g_pAppManager->GetClientExoApp()->GetInGameGui()->SwitchToSWInGameGui(
        CGuiInGame::SCREEN_JOURNAL);
}
// PC 0x006755E0 GOG 0x00675380
void CSWGuiInGameMenu::OnOptButtonPressed(CSWGuiControl* pControl)
{
    g_pAppManager->GetClientExoApp()->GetInGameGui()->SwitchToSWInGameGui(
        CGuiInGame::SCREEN_OPTIONS);
}
// PC 0x00675600 GOG 0x006753A0
void CSWGuiInGameMenu::OnMsgButtonPressed(CSWGuiControl* pControl)
{
    g_pAppManager->GetClientExoApp()->GetInGameGui()->SwitchToSWInGameGui(
        CGuiInGame::SCREEN_MESSAGES);
}
// PC 0x00677AA0 GOG 0x00677840 Xbox 0x0004AC60
void CSWGuiMessageBox::FixMessageLabel()
{
    CSWGuiExtent cPanel = m_cPanelExtent;
    CSWGuiExtent cMessage = m_cMessageExtent;
    CSWGuiExtent cControl;
#ifdef _XBOX
    CSWGuiExtent cPrompt;
#endif

    if (m_bHasIcon)
    {
        cPanel.m_nHeight += 32;
        cMessage.m_nTop += 32;
        cPanel.m_nTop -= 16;
    }
#ifdef _XBOX
    if (!m_bShowButtons || m_bHideButtons)
    {
        cPanel.m_nHeight -= m_nLblABottomOffset - 15;
        cPanel.m_nTop += (m_nLblABottomOffset - 15) / 2;
    }

    if (m_lblOk.m_bVisible)
    {
        cControl = m_lblOk.m_cExtent;
        cControl.m_nWidth = 30;
        m_lblOk.SetExtent(cControl);
        while (m_lblOk.m_cText.GetIdealHeight() != m_lblOk.m_cText.GetFontHeight())
        {
            cControl.m_nWidth += 10;
            m_lblOk.SetExtent(cControl);
        }
        if (cPanel.m_nWidth <= m_lblA.m_cExtent.m_nWidth + cControl.m_nWidth - 2)
            cPanel.m_nWidth = m_lblA.m_cExtent.m_nWidth + cControl.m_nWidth - 2;
    }
    if (m_lblCancel.m_bVisible)
    {
        cControl = m_lblCancel.m_cExtent;
        cControl.m_nWidth = 30;
        m_lblCancel.SetExtent(cControl);
        while (m_lblCancel.m_cText.GetIdealHeight() != m_lblCancel.m_cText.GetFontHeight())
        {
            cControl.m_nWidth += 10;
            m_lblCancel.SetExtent(cControl);
        }
        if (cPanel.m_nWidth <= m_lblB.m_cExtent.m_nWidth + cControl.m_nWidth - 2)
            cPanel.m_nWidth = m_lblB.m_cExtent.m_nWidth + cControl.m_nWidth - 2;
    }
#else
    if (m_bShowButtons && !m_bHideButtons)
    {
        if (!m_bAllowCancel)
        {
            cPanel.m_nHeight -= m_btnCancel.m_cExtent.m_nHeight + 2;
            cPanel.m_nTop += (m_btnCancel.m_cExtent.m_nHeight + 2) / 2;
        }
    }
    else
    {
        cPanel.m_nHeight -= m_btnOk.m_cExtent.m_nHeight;
        cPanel.m_nTop += m_btnOk.m_cExtent.m_nHeight / 2;
    }

    if (m_btnOk.m_bVisible)
    {
        cControl = m_btnOk.m_cExtent;
        cControl.m_nWidth = 100;
        m_btnOk.SetExtent(cControl);
        while (m_btnOk.m_cText.GetIdealHeight() != m_btnOk.m_cText.GetFontHeight())
        {
            cControl.m_nWidth += 10;
            m_btnOk.SetExtent(cControl);
        }
        cControl.m_nWidth += 2 * m_btnOk.m_cBorder.m_cParams.m_nInnerOffset;
        m_btnOk.SetExtent(cControl);
        if (cPanel.m_nWidth <= cControl.m_nWidth - 2)
            cPanel.m_nWidth = cControl.m_nWidth - 2;
    }
    if (m_btnCancel.m_bVisible)
    {
        cControl = m_btnCancel.m_cExtent;
        cControl.m_nWidth = 100;
        m_btnCancel.SetExtent(cControl);
        while (m_btnCancel.m_cText.GetIdealHeight() != m_btnCancel.m_cText.GetFontHeight())
        {
            cControl.m_nWidth += 10;
            m_btnCancel.SetExtent(cControl);
        }
        cControl.m_nWidth += 2 * m_btnCancel.m_cBorder.m_cParams.m_nInnerOffset;
        m_btnCancel.SetExtent(cControl);
        if (cPanel.m_nWidth <= cControl.m_nWidth - 2)
            cPanel.m_nWidth = cControl.m_nWidth - 2;
    }
#endif

#ifndef _XBOX
    if (m_nStyle != 0)
    {
        cPanel.m_nHeight = 300;
        cPanel.m_nWidth = 400;
        cPanel.m_nLeft =
            g_pAppManager->GetClientExoApp()->GetSWGuiManager()->m_nWidth / 2 -
            cPanel.m_nWidth / 2;
    }
#endif
    cMessage.m_nWidth += cPanel.m_nWidth - m_cPanelExtent.m_nWidth;
    SetExtent(cPanel);
#ifndef _XBOX
    if (m_nStyle != 0)
    {
        cMessage.m_nHeight = 208;
        cMessage.m_nWidth = 334;
        cMessage.m_nLeft = 33;
        cMessage.m_nTop = 27;
    }
#endif
    m_lbMessage.SetExtent(cMessage);
    m_lbMessage.SetScrollBarExtent(16, TRUE);
    AddMessageLabel();
#ifndef _XBOX
    int nScrollWidth = m_lbMessage.m_cScrollBar.m_cExtent.m_nWidth;
    m_lbMessage.SetScrollBarExtent(0, TRUE);
#endif

    if (m_lbMessage.IsOversized())
    {
        int nFontHeight = m_lblMessage.m_cText.GetFontHeight();
        while (m_lbMessage.IsOversized() &&
               (cPanel.m_nWidth < 440 || cPanel.m_nHeight < 280))
        {
            if (cPanel.m_nHeight > 160 && cPanel.m_nWidth < 440)
            {
                cMessage.m_nWidth += 40;
                cPanel.m_nWidth += 40;
                cPanel.m_nLeft -= 20;
                m_lbMessage.SetExtent(cMessage);
                AddMessageLabel();
                if (!m_lbMessage.IsOversized())
                    break;
            }
            if (cPanel.m_nHeight < 280)
            {
                cMessage.m_nHeight += nFontHeight;
                cPanel.m_nHeight += nFontHeight;
                cPanel.m_nTop -= nFontHeight / 2;
                m_lbMessage.SetExtent(cMessage);
                AddMessageLabel();
            }
        }
        SetExtent(cPanel);
    }

#ifdef _XBOX
    if (m_lbMessage.IsOversized())
        m_lblRAnalog.SetVisible(TRUE);
    else
    {
        m_lblRAnalog.SetVisible(FALSE);
        m_lbMessage.SetScrollBarExtent(0, TRUE);
    }
    cControl = m_lblRAnalog.m_cExtent;
    CSWGuiExtent* pListExtent = &m_lbMessage.m_cExtent;
    cPrompt = *pListExtent;
    cControl.m_nTop = cPrompt.m_nHeight / 2 - cControl.m_nHeight / 2 + cPrompt.m_nTop;
    cControl.m_nLeft = m_cExtent.m_nWidth - m_nLblRAnalogRightOffset;
    m_lblRAnalog.SetExtent(cControl);
    cControl = m_lblIcon.m_cExtent;
    cControl.m_nLeft = m_cExtent.m_nWidth / 2 - cControl.m_nWidth / 2;
    m_lblIcon.SetExtent(cControl);
    if (m_bAllowCancel)
    {
        cControl = m_lblOk.m_cExtent;
        cPrompt = m_lblA.m_cExtent;
        cPrompt.m_nTop = pListExtent->m_nTop + pListExtent->m_nHeight + 25;
        cPrompt.m_nLeft = 23;
        m_lblA.SetExtent(cPrompt);
        cControl.m_nTop = cPrompt.m_nTop;
        cControl.m_nLeft = cPrompt.m_nLeft + 37;
        m_lblOk.SetExtent(cControl);
        cControl = m_lblCancel.m_cExtent;
        CSWGuiExtent* pBExtent = &m_lblB.m_cExtent;
        cPrompt = *pBExtent;
        cPrompt.m_nTop = m_lblA.m_cExtent.m_nTop;
        cPrompt.m_nLeft = cPanel.m_nWidth - 117;
        m_lblB.SetExtent(cPrompt);
        cControl.m_nTop = cPrompt.m_nTop;
        cControl.m_nLeft = pBExtent->m_nLeft + pBExtent->m_nWidth + 10;
        m_lblCancel.SetExtent(cControl);
    }
    else
    {
        cControl = m_lblOk.m_cExtent;
        cPrompt = m_lblA.m_cExtent;
        cPrompt.m_nTop = pListExtent->m_nTop + pListExtent->m_nHeight + 25;
        cPrompt.m_nLeft = m_cExtent.m_nWidth / 2 - (cPrompt.m_nWidth + cControl.m_nWidth + 10) / 2;
        m_lblA.SetExtent(cPrompt);
        cControl.m_nTop = cPrompt.m_nTop;
        cControl.m_nLeft = cPrompt.m_nLeft + 37;
        m_lblOk.SetExtent(cControl);
    }
#else
    if (m_lbMessage.IsOversized())
    {
        m_lbMessage.SetScrollBarExtent(nScrollWidth, TRUE);
        AddMessageLabel();
    }

    int nCenter = m_cExtent.m_nWidth / 2;
    cControl = m_lblIcon.m_cExtent;
    cControl.m_nLeft = nCenter - cControl.m_nWidth / 2;
    m_lblIcon.SetExtent(cControl);
    if (m_nStyle != 0)
    {
        cControl.m_nTop = 245;
        cControl.m_nHeight = 28;
        cControl.m_nWidth = 120;
        cControl.m_nLeft = cPanel.m_nWidth / 2 - cControl.m_nWidth / 2;
    }
    else
    {
        cControl = m_btnOk.m_cExtent;
        cControl.m_nTop = m_lbMessage.m_cExtent.m_nHeight + m_lbMessage.m_cExtent.m_nTop + 4;
        cControl.m_nLeft = nCenter - cControl.m_nWidth / 2;
    }
    m_btnOk.SetExtent(cControl);
    cControl = m_btnCancel.m_cExtent;
    cControl.m_nTop = m_btnOk.m_cExtent.m_nHeight + m_btnOk.m_cExtent.m_nTop + 2;
    cControl.m_nLeft = nCenter - cControl.m_nWidth / 2;
    m_btnCancel.SetExtent(cControl);
    CenterPanel();
#endif
}
// PC 0x00675620 GOG 0x006753C0
void CSWGuiInGameMenu::HandleInputEvent(int nEvent, int nState)
{
    switch (nEvent)
    {
    case GUIEVENT_PREVIOUS_MENU:
        if (nState & 1)
            HandleInputEvent(GUIEVENT_LEFT_TRIGGER, 1);
        break;
    case GUIEVENT_NEXT_MENU:
        if (nState & 1)
            HandleInputEvent(GUIEVENT_RIGHT_TRIGGER, 1);
        break;
    }
    return CSWGuiPanel::HandleInputEvent(nEvent, nState);
}
// PC 0x006780A0 GOG 0x00677E40 Xbox 0x0004D160
void CSWGuiControllerLossBox::OnPanelAdded()
{
    SetAllowCancel(FALSE);
    SetMessage(STRREF_CONTROLLER_LOST);
    m_pCallbackObject = this;
    m_pCallback = (CSWGuiHandler)&CSWGuiControllerLossBox::OnAccept;
    m_pCallbackControl = NULL;
    CSWGuiMessageBox::OnPanelAdded();
}
// PC 0x00675680 GOG 0x00675420 Xbox 0x00050D50
void CSWGuiInGameMessages::HandleInputEvent(int nEvent, int nState)
{
    if (nState != 0)
    {
        switch (nEvent)
        {
        case GUIEVENT_B_BUTTON:
        case GUIEVENT_X_BUTTON:
        case GUIEVENT_START_BUTTON:
        case GUIEVENT_BACK_BUTTON:
        case GUIEVENT_EXIT:
            SetToBeRemoved(FALSE);
            break;
        }

        static int nModeIdx = 0;
        int nModeSequence[] = { GUIEVENT_Y_BUTTON, GUIEVENT_DPAD_LEFT,
                                GUIEVENT_A_BUTTON, GUIEVENT_Y_BUTTON };
        if (nEvent != nModeSequence[nModeIdx])
            nModeIdx = 0;
        if (nEvent == nModeSequence[nModeIdx])
        {
            if (++nModeIdx == 4)
            {
                char szMessage[] = "Pvpfh!kw,!Ekexkh!";
                nModeIdx = 0;
                for (unsigned int i = 0; i < sizeof(szMessage) - 1; i++)
                    szMessage[i] -= i & 3;
                {
                    CExoString sMessage(szMessage);
                    CClientExoApp* pClient = g_pAppManager->GetClientExoApp();
                    pClient->GetInGameGui()->AppendToMsgBuffer(sMessage, CGuiInGame::MESSAGE_MASK_HS_MODE, 0);
                }
                g_nHSMode = 1;
                g_pAppManager->GetClientExoApp()->GetInGameGui()->UpdateMessageGUI(NULL);

            }
        }
    }
    return CSWGuiPanel::HandleInputEvent(nEvent, nState);
}
// PC 0x006780E0 GOG 0x00677E80 Xbox 0x0004D2A0
CSWGuiStatusSummary::CSWGuiStatusSummary(CSWGuiManager* pManager)
    : CSWGuiPanel(pManager)
{
#ifdef _XBOX
    StartLoadFromLayout("statussummary_x");
#else
    StartLoadFromLayout("statussummary_p");
#endif
    InitControl(m_aStatusLabels[GUI_STATUS_JOURNAL], "LBL_JOURNAL", TRUE);
    InitControl(m_aStatusDescriptions[GUI_STATUS_JOURNAL], "LBL_JOURNAL_DESC", TRUE);
    InitControl(m_aStatusLabels[GUI_STATUS_CREDITS], "LBL_CREDITS", TRUE);
    InitControl(m_aStatusDescriptions[GUI_STATUS_CREDITS], "LBL_CREDITS_DESC", TRUE);
    InitControl(m_aStatusLabels[GUI_STATUS_XP], "LBL_XP", TRUE);
    InitControl(m_aStatusDescriptions[GUI_STATUS_XP], "LBL_XP_DESC", TRUE);
    InitControl(m_aStatusLabels[GUI_STATUS_STEALTH_XP], "LBL_STEALTH", TRUE);
    InitControl(m_aStatusDescriptions[GUI_STATUS_STEALTH_XP], "LBL_STEALTH_DESC", TRUE);
    InitControl(m_aStatusLabels[GUI_STATUS_DARK_SHIFT], "LBL_DARKSIDE", TRUE);
    InitControl(m_aStatusDescriptions[GUI_STATUS_DARK_SHIFT], "LBL_DARKSIDE_DESC", TRUE);
    InitControl(m_aStatusLabels[GUI_STATUS_LIGHT_SHIFT], "LBL_LIGHTSIDE", TRUE);
    InitControl(m_aStatusDescriptions[GUI_STATUS_LIGHT_SHIFT], "LBL_LIGHTSIDE_DESC", TRUE);
    InitControl(m_aStatusLabels[GUI_STATUS_NET_SHIFT], "LBL_NETSHIFT", TRUE);
    InitControl(m_aStatusDescriptions[GUI_STATUS_NET_SHIFT], "LBL_NETSHIFT_DESC", TRUE);
    InitControl(m_aStatusLabels[GUI_STATUS_ITEM_RECEIVED], "LBL_RECEIVED", TRUE);
    InitControl(m_aStatusDescriptions[GUI_STATUS_ITEM_RECEIVED], "LBL_RECEIVED_DESC", TRUE);
    InitControl(m_aStatusLabels[GUI_STATUS_ITEM_LOST], "LBL_LOST", TRUE);
    InitControl(m_aStatusDescriptions[GUI_STATUS_ITEM_LOST], "LBL_LOST_DESC", TRUE);
    InitControl(m_aStatusLabels[GUI_STATUS_INFLUENCE_GAIN], "LBL_INFLUENCE_RECV", TRUE);
    InitControl(m_aStatusDescriptions[GUI_STATUS_INFLUENCE_GAIN], "LBL_INFLUENCE_RECV_DESC", TRUE);
    InitControl(m_aStatusLabels[GUI_STATUS_INFLUENCE_LOST], "LBL_INFLUENCE_LOST", TRUE);
    InitControl(m_aStatusDescriptions[GUI_STATUS_INFLUENCE_LOST], "LBL_INFLUENCE_LOST_DESC", TRUE);
    InitControl(m_aStatusLabels[GUI_STATUS_MAX_FP_GAIN], "LBL_MAX_FP_GAINED", TRUE);
    InitControl(m_aStatusDescriptions[GUI_STATUS_MAX_FP_GAIN], "LBL_MAX_FP_GAINED_DESC", TRUE);
    InitControl(m_aStatusLabels[GUI_STATUS_MAX_FP_LOST], "LBL_MAX_FP_LOST", TRUE);
    InitControl(m_aStatusDescriptions[GUI_STATUS_MAX_FP_LOST], "LBL_MAX_FP_LOST_DESC", TRUE);
#ifdef _XBOX
    InitControl(m_lblA, "LBL_A", TRUE);
    InitControl(m_lblOk, "LBL_OK", TRUE);
    StopLoadFromLayout();
#else
    CSWGuiButton* pOk = &m_btnOk;
    InitControl(*pOk, "BTN_OK", TRUE);
    StopLoadFromLayout();
    pOk->SetFocusable(FALSE);
    pOk->AddEvent(GUIEVENT_A_BUTTON, this,
                  (CSWGuiHandler)&CSWGuiPanel::OnAButtonPressed);
#endif
    m_cStatusSummary.m_bDisplaySPending = 0;
    m_cStatusSummary.m_bSoundPending = 0;
    m_cStatusSummary.m_bItemReceived = 0;
    m_cStatusSummary.m_bItemLost = 0;
    m_cStatusSummary.m_bJournal = 0;
    m_cStatusSummary.m_bLevelUpSound = 0;
    m_cStatusSummary.m_bNewQuestSound = 0;
    m_cStatusSummary.m_bCompleteSound = 0;
    m_cStatusSummary.m_bDarkAlignSound = 0;
    m_cStatusSummary.m_bLightAlignSound = 0;
    m_cStatusSummary.m_nCredits = 0;
    m_cStatusSummary.m_bCreditsNet = 0;
    m_cStatusSummary.m_nLightShift = 0;
    m_cStatusSummary.m_nDarkShift = 0;
    m_cStatusSummary.m_nExperience = 0;
    m_cStatusSummary.m_nStealthExperience = 0;
    m_cStatusSummary.m_nInfluenceGain = 0;
    m_cStatusSummary.m_nInfluenceLost = 0;
    m_cStatusSummary.m_nMaxForcePointsGain = 0;
    m_cStatusSummary.m_nMaxForcePointsLost = 0;
    m_cStatusSummary.m_nSuppressed = 0;
    m_bAlignmentShifted = FALSE;

#ifndef _XBOX
    m_bPositioned = 1;
#endif
}

// Dead code: not in the PC executable
void CSWGuiStatusSummary::Clear()
{
    m_cStatusSummary.m_bDisplaySPending = 0;
    m_cStatusSummary.m_bSoundPending = 0;
    m_cStatusSummary.m_bItemReceived = 0;
    m_cStatusSummary.m_bItemLost = 0;
    m_cStatusSummary.m_bJournal = 0;
    m_cStatusSummary.m_bLevelUpSound = 0;
    m_cStatusSummary.m_bNewQuestSound = 0;
    m_cStatusSummary.m_bCompleteSound = 0;
    m_cStatusSummary.m_bDarkAlignSound = 0;
    m_cStatusSummary.m_bLightAlignSound = 0;
    m_cStatusSummary.m_bCreditsNet = 0;
    m_cStatusSummary.m_nCredits = 0;
    m_cStatusSummary.m_nLightShift = 0;
    m_cStatusSummary.m_nDarkShift = 0;
    m_cStatusSummary.m_nExperience = 0;
    m_cStatusSummary.m_nStealthExperience = 0;
    m_cStatusSummary.m_nInfluenceGain = 0;
    m_cStatusSummary.m_nInfluenceLost = 0;
    m_cStatusSummary.m_nMaxForcePointsGain = 0;
    m_cStatusSummary.m_nMaxForcePointsLost = 0;
}
// PC 0x006758B0 GOG 0x00675650 Xbox 0x0004A560
void CSWGuiInGameMessages::ShowDialogMessages()
{
    m_lbMessages.SetVisible(FALSE);
    CSWGuiListBox* pDialog = &m_lbDialog;
    pDialog->SetVisible(TRUE);
    m_lbCombat.SetVisible(FALSE);
    m_lbEffectsGood.SetVisible(FALSE);
    m_lbEffectsBad.SetVisible(FALSE);
    m_lblEffectsGood.SetVisible(FALSE);
    m_lblEffectsBad.SetVisible(FALSE);

#ifdef _XBOX
    CSWGuiTextParams* pParams = &m_lblDialog.m_cText.m_cParams;
    pParams->SetColor(CGuiInGame::COLOR_NEW_HIGHLIGHT);
    pParams->m_bPulsing = 1;
    pParams = &m_lblFeedback.m_cText.m_cParams;
    pParams->SetColor(CGuiInGame::COLOR_NEW_TEXT);
    pParams->m_bPulsing = 0;
    pParams = &m_lblCombat.m_cText.m_cParams;
    pParams->SetColor(CGuiInGame::COLOR_NEW_TEXT);
    pParams->m_bPulsing = 0;
    pParams = &m_lblEffects.m_cText.m_cParams;
    pParams->SetColor(CGuiInGame::COLOR_NEW_TEXT);
    pParams->m_bPulsing = 0;
    if (m_lbDialog.m_nBottomVisibleItem - m_lbMessages.m_nTopVisibleItem + 1 < m_lbDialog.m_lItems.num &&
        m_lbDialog.m_nTopVisibleItem >= 1)
        m_lblRanalog.SetVisible(TRUE);
    else
        m_lblRanalog.SetVisible(FALSE);
#else
    m_btnDialog.m_cText.m_cParams.SetDefaultColor(CGuiInGame::COLOR_NEW_HIGHLIGHT);
    m_btnFeedback.m_cText.m_cParams.SetDefaultColor(CGuiInGame::COLOR_NEW_TEXT);
    m_btnCombat.m_cText.m_cParams.SetDefaultColor(CGuiInGame::COLOR_NEW_TEXT);
    m_btnEffects.m_cText.m_cParams.SetDefaultColor(CGuiInGame::COLOR_NEW_TEXT);
#endif
    SetActiveControl(pDialog, FALSE);
    g_pAppManager->GetClientExoApp()->GetInGameGui()->m_nMessageType =
        CGuiInGame::MESSAGE_TYPE_DIALOG;
}
// PC 0x00678800 GOG 0x006785A0 Xbox 0x0004D8F0
void CSWGuiStatusSummary::DisplayStatus()
{
    PlayPendingSounds();

    for (int nStatus = 0; nStatus < GUI_STATUS_COUNT; nStatus++)
    {
        BOOL bShow = FALSE;
        switch (nStatus)
        {
        case GUI_STATUS_JOURNAL:
            bShow = m_cStatusSummary.m_bJournal;
            break;
        case GUI_STATUS_CREDITS:
            bShow = m_cStatusSummary.m_nCredits != 0;
            break;
        case GUI_STATUS_XP:
            bShow = m_cStatusSummary.m_nExperience != 0;
            break;
        case GUI_STATUS_STEALTH_XP:
            bShow = m_cStatusSummary.m_nStealthExperience != 0;
            break;
        case GUI_STATUS_DARK_SHIFT:
            bShow = m_cStatusSummary.m_nDarkShift > m_cStatusSummary.m_nLightShift;
            break;
        case GUI_STATUS_LIGHT_SHIFT:
            bShow = m_cStatusSummary.m_nLightShift > m_cStatusSummary.m_nDarkShift;
            break;
        case GUI_STATUS_ITEM_RECEIVED:
            bShow = m_cStatusSummary.m_bItemReceived;
            break;
        case GUI_STATUS_ITEM_LOST:
            bShow = m_cStatusSummary.m_bItemLost;
            break;
        case GUI_STATUS_INFLUENCE_GAIN:
            bShow = m_cStatusSummary.m_nInfluenceGain;
            break;
        case GUI_STATUS_INFLUENCE_LOST:
            bShow = m_cStatusSummary.m_nInfluenceLost;
            break;
        case GUI_STATUS_MAX_FP_GAIN:
            bShow = m_cStatusSummary.m_nMaxForcePointsGain;
            break;
        case GUI_STATUS_MAX_FP_LOST:
            bShow = m_cStatusSummary.m_nMaxForcePointsLost;
            break;
        }
        if (bShow)
            g_pAppManager->GetClientExoApp()->GetInGameGui()->ShowFlashingStatus(nStatus);
    }

    m_cStatusSummary.m_bDisplaySPending = 0;
    m_cStatusSummary.m_bSoundPending = 0;
    m_cStatusSummary.m_bItemReceived = 0;
    m_cStatusSummary.m_bItemLost = 0;
    m_cStatusSummary.m_bJournal = 0;
    m_cStatusSummary.m_bLevelUpSound = 0;
    m_cStatusSummary.m_bNewQuestSound = 0;
    m_cStatusSummary.m_bCompleteSound = 0;
    m_cStatusSummary.m_bDarkAlignSound = 0;
    m_cStatusSummary.m_bLightAlignSound = 0;
    m_cStatusSummary.m_bCreditsNet = 0;
    m_cStatusSummary.m_nCredits = 0;
    m_cStatusSummary.m_nLightShift = 0;
    m_cStatusSummary.m_nDarkShift = 0;
    m_cStatusSummary.m_nExperience = 0;
    m_cStatusSummary.m_nStealthExperience = 0;
    m_cStatusSummary.m_nInfluenceGain = 0;
    m_cStatusSummary.m_nInfluenceLost = 0;
    m_cStatusSummary.m_nMaxForcePointsGain = 0;
    m_cStatusSummary.m_nMaxForcePointsLost = 0;
}
// PC 0x00675960 GOG 0x00675700 Xbox 0x0004A670
void CSWGuiInGameMessages::ShowFeedbackMessages()
{
    CSWGuiListBox* pMessages = &m_lbMessages;
    pMessages->SetVisible(TRUE);
    m_lbDialog.SetVisible(FALSE);
    m_lbCombat.SetVisible(FALSE);
    m_lbEffectsGood.SetVisible(FALSE);
    m_lbEffectsBad.SetVisible(FALSE);
    m_lblEffectsGood.SetVisible(FALSE);
    m_lblEffectsBad.SetVisible(FALSE);
#ifdef _XBOX
    CSWGuiTextParams* pParams = &m_lblFeedback.m_cText.m_cParams;
    pParams->SetColor(CGuiInGame::COLOR_NEW_HIGHLIGHT);
    pParams->m_bPulsing = 1;
    pParams = &m_lblDialog.m_cText.m_cParams;
    pParams->SetColor(CGuiInGame::COLOR_NEW_TEXT);
    pParams->m_bPulsing = 0;
    pParams = &m_lblCombat.m_cText.m_cParams;
    pParams->SetColor(CGuiInGame::COLOR_NEW_TEXT);
    pParams->m_bPulsing = 0;
    pParams = &m_lblEffects.m_cText.m_cParams;
    pParams->SetColor(CGuiInGame::COLOR_NEW_TEXT);
    pParams->m_bPulsing = 0;
    if (m_lbMessages.m_nBottomVisibleItem - m_lbMessages.m_nTopVisibleItem + 1 < m_lbMessages.m_lItems.num &&
        m_lbMessages.m_nTopVisibleItem >= 1)
        m_lblRanalog.SetVisible(TRUE);
    else
        m_lblRanalog.SetVisible(FALSE);
#else
    m_btnDialog.m_cText.m_cParams.SetDefaultColor(CGuiInGame::COLOR_NEW_TEXT);
    m_btnFeedback.m_cText.m_cParams.SetDefaultColor(CGuiInGame::COLOR_NEW_HIGHLIGHT);
    m_btnCombat.m_cText.m_cParams.SetDefaultColor(CGuiInGame::COLOR_NEW_TEXT);
    m_btnEffects.m_cText.m_cParams.SetDefaultColor(CGuiInGame::COLOR_NEW_TEXT);
#endif
    SetActiveControl(pMessages, FALSE);
    g_pAppManager->GetClientExoApp()->GetInGameGui()->m_nMessageType =
        CGuiInGame::MESSAGE_TYPE_FEEDBACK;
}
// PC 0x00675A10 GOG 0x006757B0 Xbox 0x0004A780
void CSWGuiInGameMessages::ShowCombatMessages()
{
    m_lbMessages.SetVisible(FALSE);
    m_lbDialog.SetVisible(FALSE);
    m_lbEffectsGood.SetVisible(FALSE);
    m_lbEffectsBad.SetVisible(FALSE);
    CSWGuiListBox* pCombat = &m_lbCombat;
    pCombat->SetVisible(TRUE);
    m_lblEffectsGood.SetVisible(FALSE);
    m_lblEffectsBad.SetVisible(FALSE);

#ifdef _XBOX
    CSWGuiTextParams* pParams = &m_lblFeedback.m_cText.m_cParams;
    pParams->SetColor(CGuiInGame::COLOR_NEW_TEXT);
    pParams->m_bPulsing = 0;
    pParams = &m_lblDialog.m_cText.m_cParams;
    pParams->SetColor(CGuiInGame::COLOR_NEW_TEXT);
    pParams->m_bPulsing = 0;
    pParams = &m_lblCombat.m_cText.m_cParams;
    pParams->SetColor(CGuiInGame::COLOR_NEW_HIGHLIGHT);
    pParams->m_bPulsing = 1;
    pParams = &m_lblEffects.m_cText.m_cParams;
    pParams->SetColor(CGuiInGame::COLOR_NEW_TEXT);
    pParams->m_bPulsing = 0;
    if (m_lbCombat.m_nBottomVisibleItem - m_lbCombat.m_nTopVisibleItem + 1 < m_lbCombat.m_lItems.num &&
        m_lbCombat.m_nTopVisibleItem >= 1)
        m_lblRanalog.SetVisible(TRUE);
    else
        m_lblRanalog.SetVisible(FALSE);
#else
    m_btnDialog.m_cText.m_cParams.SetDefaultColor(CGuiInGame::COLOR_NEW_TEXT);
    m_btnFeedback.m_cText.m_cParams.SetDefaultColor(CGuiInGame::COLOR_NEW_TEXT);
    m_btnCombat.m_cText.m_cParams.SetDefaultColor(CGuiInGame::COLOR_NEW_HIGHLIGHT);
    m_btnEffects.m_cText.m_cParams.SetDefaultColor(CGuiInGame::COLOR_NEW_TEXT);
#endif
    SetActiveControl(pCombat, FALSE);
    g_pAppManager->GetClientExoApp()->GetInGameGui()->m_nMessageType =
        CGuiInGame::MESSAGE_TYPE_COMBAT;
}
// PC 0x00678930 GOG 0x006786D0 Xbox 0x0004DA10
void CSWGuiStatusSummary::OnPanelAdded()
{
#ifdef _XBOX
    float fScaleX = 1.0f;
    float fScaleY = 1.0f;
    int nTop = (int)(fScaleY * 10.0f);
    int nWidth = (int)(fScaleX * 150.0f);
#endif

    BOOL bJournal = FALSE;
    CExoString sDescription;
    CSWGuiExtent cExtent;
    cExtent.m_nLeft = cExtent.m_nTop = cExtent.m_nWidth = cExtent.m_nHeight = 0;

    PlayPendingSounds();
    if (m_cStatusSummary.m_nDarkShift || m_cStatusSummary.m_nLightShift)
        m_bAlignmentShifted = TRUE;

#ifndef _XBOX
    float fScaleX = 1.0f;
    float fScaleY = 1.0f;
    if (g_pAppManager->GetClientExoApp()->GetSWGuiManager() != NULL)
    {
        fScaleX = (float)g_pAppManager->GetClientExoApp()->GetSWGuiManager()->m_nWidth / (float)g_nGUIWidth;
        fScaleY = (float)g_pAppManager->GetClientExoApp()->GetSWGuiManager()->m_nHeight / (float)g_nGUIHeight;
    }
    int nTop = (int)(fScaleY * 10.0f);
    int nWidth = (int)(fScaleX * 150.0f);
#endif

    for (int nStatus = 0; nStatus < GUI_STATUS_COUNT; nStatus++)
    {
        BOOL bShow = FALSE;
        BOOL bFlash = TRUE;
        BOOL bSetDescription = FALSE;
        switch (nStatus)
        {
        case GUI_STATUS_JOURNAL:
            bShow = m_cStatusSummary.m_bJournal;
            bJournal = bShow;
            break;
        case GUI_STATUS_CREDITS:
            bShow = m_cStatusSummary.m_nCredits != 0 || m_cStatusSummary.m_bCreditsNet;
            if (bShow)
            {
                bSetDescription = TRUE;
                if (m_cStatusSummary.m_nCredits >= 0)
                {
                    g_pTlkTable->SetCustomToken(0, m_cStatusSummary.m_nCredits);
                    sDescription = g_pAppManager->GetClientExoApp()->GetGUIString(STRREF_CREDITS_RECEIVED);
                }
                else
                {
                    g_pTlkTable->SetCustomToken(0, -m_cStatusSummary.m_nCredits);
                    sDescription = g_pAppManager->GetClientExoApp()->GetGUIString(STRREF_CREDITS_LOST);
                }
                if (m_cStatusSummary.m_bCreditsNet)
                    sDescription = g_pAppManager->GetClientExoApp()->GetGUIString(STRREF_NET_CHANGE) + sDescription;
            }
            break;
        case GUI_STATUS_XP:
            bShow = m_cStatusSummary.m_nExperience != 0;
            if (bShow)
            {
                bSetDescription = TRUE;
                g_pTlkTable->SetCustomToken(0, m_cStatusSummary.m_nExperience);
                sDescription = g_pAppManager->GetClientExoApp()->GetGUIString(STRREF_XP_RECEIVED);
            }
            break;
        case GUI_STATUS_STEALTH_XP:
            bShow = m_cStatusSummary.m_nStealthExperience != 0;
            if (bShow)
            {
                bSetDescription = TRUE;
                g_pTlkTable->SetCustomToken(0, m_cStatusSummary.m_nStealthExperience);
                sDescription = g_pAppManager->GetClientExoApp()->GetGUIString(STRREF_STEALTH_XP_RECEIVED);
            }
            break;
        case GUI_STATUS_DARK_SHIFT:
            bShow = m_cStatusSummary.m_nDarkShift > 0;
            bFlash = m_cStatusSummary.m_nDarkShift > m_cStatusSummary.m_nLightShift;
            break;
        case GUI_STATUS_LIGHT_SHIFT:
            bShow = m_cStatusSummary.m_nLightShift > 0;
            bFlash = m_cStatusSummary.m_nLightShift > m_cStatusSummary.m_nDarkShift;
            break;
        case GUI_STATUS_NET_SHIFT:
            bShow = m_cStatusSummary.m_nLightShift > 0 &&
                    m_cStatusSummary.m_nDarkShift > 0 &&
                    m_cStatusSummary.m_nLightShift != m_cStatusSummary.m_nDarkShift;
            bFlash = FALSE;
            if (bShow)
            {
                bSetDescription = TRUE;
                if (m_cStatusSummary.m_nLightShift > m_cStatusSummary.m_nDarkShift)
                {
                    sDescription = g_pAppManager->GetClientExoApp()->GetGUIString(STRREF_NET_LIGHT_SHIFT);
                    m_aStatusLabels[GUI_STATUS_NET_SHIFT].m_cBorder.m_cParams.SetFillImage(
                        m_aStatusLabels[GUI_STATUS_LIGHT_SHIFT].m_cBorder.m_cParams.m_cFillImage, FALSE);
                }
                else
                {
                    sDescription = g_pAppManager->GetClientExoApp()->GetGUIString(STRREF_NET_DARK_SHIFT);
                    m_aStatusLabels[GUI_STATUS_NET_SHIFT].m_cBorder.m_cParams.SetFillImage(
                        m_aStatusLabels[GUI_STATUS_DARK_SHIFT].m_cBorder.m_cParams.m_cFillImage, FALSE);
                }
            }
            break;
        case GUI_STATUS_ITEM_RECEIVED:
        {
#ifdef _XBOX
            CExoArrayList<CExoLocString>* pItems = &g_pAppManager->GetClientExoApp()->GetInGameGui()->m_aItemsReceived;
            CExoString sItems;
            for (int nItem = 0; nItem < pItems->num; nItem++)
#else
            CGuiInGame* pInGameGui = g_pAppManager->GetClientExoApp()->GetInGameGui();
            CExoString sItems;
            for (int nItem = 0; nItem < pInGameGui->m_aItemsReceived.num; nItem++)
#endif
            {
#ifdef _XBOX
                CExoLocString sLocName((*pItems)[nItem]);
#else
                CExoLocString sLocName(pInGameGui->m_aItemsReceived[nItem]);
#endif
                CExoString sName;
                sLocName.GetString(g_pAppManager->GetClientExoApp()->GetClientLanguage(), &sName, 0);
                if (sItems == "")
                    sItems = sName + "\n";
                else
                    sItems.Format("%s%s\n", sItems.CStr(), sName.CStr());
                int nTokenStart = sItems.Find('<');
                int nCustomStart = sItems.Find('{');
                if (nTokenStart != -1 || nCustomStart != -1)
                    g_pSWTlkTable->ParseStr(sItems,
                        g_pAppManager->GetClientExoApp()->GetSWParty()->GetPlayerCharacter(), 0, 1);
            }
            if (sItems == "")
                bShow = FALSE;
            else
            {
                bShow = TRUE;
                bSetDescription = TRUE;
                g_pTlkTable->SetCustomToken(0, sItems);
                sDescription = g_pAppManager->GetClientExoApp()->GetGUIString(STRREF_ITEMS_RECEIVED);
            }
            break;
        }
        case GUI_STATUS_ITEM_LOST:
            bShow = m_cStatusSummary.m_bItemLost;
            break;
        case GUI_STATUS_INFLUENCE_GAIN:
        case GUI_STATUS_INFLUENCE_LOST:
        {
            CExoString sNames;
            int nNPC = 0;
            CSWPartyTable* pPartyTable = g_pAppManager->GetServerExoApp()->GetPartyTable();
            int nMask = nStatus == GUI_STATUS_INFLUENCE_GAIN ? m_cStatusSummary.m_nInfluenceGain
                                                              : m_cStatusSummary.m_nInfluenceLost;
            for (; nNPC < INFLUENCE_NPC_COUNT; nNPC++)
            {
                if (!((nMask >> nNPC) & 1))
                    continue;
                CExoString sName;
                switch (nNPC)
                {
                case NPC_ATTON:
                    sName = g_pSWTlkTable->Fetch(STRREF_NAME_ATTON, NULL, 0, 0);
                    break;
                case NPC_BAO_DUR:
                    sName = g_pSWTlkTable->Fetch(STRREF_NAME_BAO_DUR, NULL, 0, 0);
                    break;
                case NPC_MANDALORE:
                    sName = g_pSWTlkTable->Fetch(STRREF_NAME_MANDALORE, NULL, 0, 0);
                    break;
                case NPC_G0T0:
                    sName = g_pSWTlkTable->Fetch(STRREF_NAME_G0T0, NULL, 0, 0);
                    break;
                case NPC_HANDMAIDEN:
                    sName = g_pSWTlkTable->Fetch(STRREF_NAME_HANDMAIDEN, NULL, 0, 0);
                    break;
                case NPC_HK_47:
                    sName = g_pSWTlkTable->Fetch(STRREF_NAME_HK_47, NULL, 0, 0);
                    break;
                case NPC_KREIA:
                    sName = g_pSWTlkTable->Fetch(STRREF_NAME_KREIA, NULL, 0, 0);
                    break;
                case NPC_MIRA:
                    sName = g_pSWTlkTable->Fetch(STRREF_NAME_MIRA, NULL, 0, 0);
                    break;
                case NPC_T3_M4:
                    sName = g_pSWTlkTable->Fetch(STRREF_NAME_T3_M4, NULL, 0, 0);
                    break;
                case NPC_VISAS:
                    sName = g_pSWTlkTable->Fetch(STRREF_NAME_VISAS, NULL, 0, 0);
                    break;
                case NPC_HANHARR:
                    sName = g_pSWTlkTable->Fetch(STRREF_NAME_HANHARR, NULL, 0, 0);
                    break;
                case NPC_DISCIPLE:
                    sName = g_pSWTlkTable->Fetch(STRREF_NAME_DISCIPLE, NULL, 0, 0);
                    break;
                case NPC_REMOTE:
                    sName = g_pSWTlkTable->Fetch(STRREF_NAME_REMOTE, NULL, 0, 0);
                    break;
                }
                if (sNames == "")
                    sNames = sName;
                else
                    sNames.Format("%s, %s", sNames.CStr(), sName.CStr());
            }
            if (sNames == "")
                bShow = FALSE;
            else
            {
                bShow = TRUE;
                bSetDescription = TRUE;
                g_pTlkTable->SetCustomToken(0, sNames);
                if (nStatus == GUI_STATUS_INFLUENCE_GAIN)
                    sDescription = g_pAppManager->GetClientExoApp()->GetGUIString(STRREF_INFLUENCE_GAINED);
                else
                    sDescription = g_pAppManager->GetClientExoApp()->GetGUIString(STRREF_INFLUENCE_LOST);
            }
            break;
        }
        case GUI_STATUS_MAX_FP_GAIN:
            bShow = m_cStatusSummary.m_nMaxForcePointsGain;
            break;
        case GUI_STATUS_MAX_FP_LOST:
            bShow = m_cStatusSummary.m_nMaxForcePointsLost;
            break;
        }

        if (bShow)
        {
            CSWGuiLabel* pLabel = &m_aStatusLabels[nStatus];
            CSWGuiLabel* pDescription = &m_aStatusDescriptions[nStatus];
            pLabel->SetVisible(TRUE);
            pDescription->SetVisible(TRUE);
            if (bSetDescription)
            {
                m_aStatusDescriptions[nStatus].m_cText.m_cParams.SetText(sDescription);
#ifndef _XBOX
                m_aStatusDescriptions[nStatus].m_cText.m_cParams.ReSetFont();
#endif
            }
            cExtent = m_aStatusLabels[nStatus].m_cExtent;
            cExtent.m_nTop = nTop;
            cExtent.m_nHeight = STATUS_ICON_SIZE;
            cExtent.m_nWidth = STATUS_ICON_SIZE;
            pLabel->SetExtent(cExtent);
            cExtent = m_aStatusDescriptions[nStatus].m_cExtent;
            cExtent.m_nTop = nTop - 1;
            if (nStatus != GUI_STATUS_ITEM_RECEIVED)
                cExtent.m_nHeight = STATUS_DESCRIPTION_HEIGHT;
            else
                cExtent.m_nHeight = m_aStatusDescriptions[GUI_STATUS_ITEM_RECEIVED].m_cText.GetIdealHeight();
            cExtent.m_nWidth = nWidth;
            pDescription->SetExtent(cExtent);
            if (nStatus == GUI_STATUS_ITEM_RECEIVED)
            {
                if (m_aStatusDescriptions[GUI_STATUS_ITEM_RECEIVED].m_cText.m_cParams.m_sText != "")
                {
                    int nItemWidth = (int)(fScaleX * 300.0f);
                    if (nItemWidth > nWidth)
                        nWidth = nItemWidth;
                    cExtent.m_nWidth = nWidth;
                    m_aStatusDescriptions[GUI_STATUS_ITEM_RECEIVED].SetExtent(cExtent);
                }
            }
            else if (m_aStatusDescriptions[nStatus].m_cText.m_cParams.m_sText != "" && nWidth < 440)
            {
                do
                {
                    if (m_aStatusDescriptions[nStatus].m_cText.GetIdealHeight() ==
                        m_aStatusDescriptions[nStatus].m_cText.GetFontHeight())
                        break;
                    nWidth += (int)(fScaleX * 20.0f);
                    cExtent.m_nWidth = nWidth;
                    pDescription->SetExtent(cExtent);
                } while (nWidth < 440);
            }
            if (bFlash)
                g_pAppManager->GetClientExoApp()->GetInGameGui()->ShowFlashingStatus(nStatus);
            if (nStatus == GUI_STATUS_ITEM_RECEIVED)
            {
#ifdef _XBOX
                nTop += m_aStatusDescriptions[GUI_STATUS_ITEM_RECEIVED].m_cText.GetIdealHeight();
#else
                int nIdealHeight = m_aStatusDescriptions[GUI_STATUS_ITEM_RECEIVED].m_cText.GetIdealHeight();
                if (nIdealHeight < STATUS_ROW_HEIGHT)
                    nTop += STATUS_ROW_HEIGHT;
                else
                    nTop += nIdealHeight;
#endif
            }
            else
                nTop += STATUS_ROW_HEIGHT;
        }
        else
        {
            CSWGuiLabel* pLabel = &m_aStatusLabels[nStatus];
            pLabel->SetVisible(FALSE);
            m_aStatusDescriptions[nStatus].SetVisible(FALSE);
        }
    }
    cExtent.m_nHeight = nTop - (int)(fScaleY * -32.0f);
    cExtent.m_nWidth = m_aStatusDescriptions[0].m_cExtent.m_nLeft - (int)(fScaleX * -10.0f) + nWidth;
    cExtent.m_nTop = (m_pManager->m_nHeight - cExtent.m_nHeight) / 2;
    cExtent.m_nLeft = (m_pManager->m_nWidth - cExtent.m_nWidth) / 2;
    SetExtent(cExtent);
    int nPanelWidth = cExtent.m_nWidth;
#ifdef _XBOX
    CSWGuiExtent cOkExtent = m_lblOk.m_cExtent;
    cExtent = m_lblA.m_cExtent;
    cExtent.m_nLeft = (nPanelWidth - cOkExtent.m_nWidth - cExtent.m_nWidth) / 2;
    cOkExtent.m_nLeft = cExtent.m_nWidth + cExtent.m_nLeft;
    cExtent.m_nTop = nTop;
    cOkExtent.m_nTop = nTop - 1;
    m_lblA.SetExtent(cExtent);
    m_lblOk.SetExtent(cOkExtent);
#else
    CSWGuiExtent* pOkExtent = &m_btnOk.m_cExtent;
    cExtent = *pOkExtent;
    cExtent.m_nTop = nTop;
    cExtent.m_nLeft = (nPanelWidth - cExtent.m_nWidth) / 2;
    m_btnOk.SetExtent(cExtent);
#endif
    m_cStatusSummary.m_bDisplaySPending = 0;
    m_cStatusSummary.m_bSoundPending = 0;
    m_cStatusSummary.m_bItemReceived = 0;
    m_cStatusSummary.m_bItemLost = 0;
    m_cStatusSummary.m_bJournal = 0;
    m_cStatusSummary.m_bLevelUpSound = 0;
    m_cStatusSummary.m_bNewQuestSound = 0;
    m_cStatusSummary.m_bCompleteSound = 0;
    m_cStatusSummary.m_bDarkAlignSound = 0;
    m_cStatusSummary.m_bLightAlignSound = 0;
    m_cStatusSummary.m_nCredits = 0;
    m_cStatusSummary.m_bCreditsNet = 0;
    m_cStatusSummary.m_nLightShift = 0;
    m_cStatusSummary.m_nDarkShift = 0;
    m_cStatusSummary.m_nExperience = 0;
    m_cStatusSummary.m_nStealthExperience = 0;
    m_cStatusSummary.m_nInfluenceGain = 0;
    m_cStatusSummary.m_nInfluenceLost = 0;
    m_cStatusSummary.m_nMaxForcePointsGain = 0;
    m_cStatusSummary.m_nMaxForcePointsLost = 0;
#ifndef _XBOX
    CSWGuiPanel::OnPanelAdded();
#endif
    if (bJournal)
        g_pAppManager->GetClientExoApp()->ShowTutorialWindow(CClientExoApp::TUTORIAL_RECEIVE_JOURNAL_ENTRY,
                                                          OBJECT_INVALID, OBJECT_INVALID, 0);
#ifndef _XBOX
    CSWGuiExtent cPanelExtent = m_cExtent;
    CSWGuiExtent cButtonExtent = *pOkExtent;
    int nMouseX = cButtonExtent.m_nLeft;
    int nMouseY = cPanelExtent.m_nTop;
    nMouseX += cPanelExtent.m_nLeft + cButtonExtent.m_nWidth / 2;
    nMouseY += cButtonExtent.m_nTop + cButtonExtent.m_nHeight / 2;
#endif
#ifndef _XBOX
    g_pGuiMan->StoreCurrentMousePosition();
    g_pGuiMan->MoveMouseToPosition(nMouseX, nMouseY);
#endif
}

#ifdef _XBOX
void CSWGuiMessageBox::HandleInputEvent(int nEvent, int nState)  // Xbox 0x0004A890
{
    if (nState != 0)
    {
        BOOL bClose = FALSE;
        switch (nEvent)
        {
        case GUIEVENT_B_BUTTON:
        case GUIEVENT_BACK_BUTTON:
            if (m_bAllowCancel != 0)
                m_bAccepted = 0;
            else
                m_bAccepted = 1;
            bClose = TRUE;
            break;
        case GUIEVENT_A_BUTTON:
        case GUIEVENT_START_BUTTON:
            m_bAccepted = 1;
            bClose = TRUE;
            break;
        case GUIEVENT_RIGHT_STICK_UP:
            m_lbMessage.HandleInputEvent(GUIEVENT_DPAD_UP, 1);
            break;
        case GUIEVENT_RIGHT_STICK_DOWN:
            m_lbMessage.HandleInputEvent(GUIEVENT_DPAD_DOWN, 1);
            break;
        }
        if (bClose)
        {
        m_bHasIcon = 0;
        m_bAllowCancel = 1;
        m_bShowButtons = 1;
        ResetButtonMessage();
        SetToBeRemoved(FALSE);
        m_pManager->PopModalPanel();
        m_pManager->PlayGuiSound(CSWGuiManager::GUISOUND_CLICKED_DEFAULT);
        if (m_pCallbackObject != NULL && m_pCallback != 0)
            (m_pCallbackObject->*m_pCallback)(m_pCallbackControl);
        if (m_nStyle != 0)
            g_pAppManager->GetClientExoApp()->SetPausedByCombat(FALSE, 0, FALSE);
        }
    }
    return CSWGuiPanel::HandleInputEvent(nEvent, nState);
}
#else
void CSWGuiMessageBox::HandleInputEvent(int nEvent, int nState)  // PC 0x00675AC0 GOG 0x00675860
{
    if (nState != 0)
    {
        switch (nEvent)
        {
        case GUIEVENT_RIGHT_STICK_UP:
            m_lbMessage.HandleInputEvent(GUIEVENT_DPAD_UP, 1);
            break;
        case GUIEVENT_RIGHT_STICK_DOWN:
            m_lbMessage.HandleInputEvent(GUIEVENT_DPAD_DOWN, 1);
            break;
        case SWGUI_MESSAGEEVENT_CANCEL:
        case GUIEVENT_B_BUTTON:
        case GUIEVENT_BACK_BUTTON:
            if (m_bAllowCancel != 0)
                m_bAccepted = 0;
            else
                m_bAccepted = 1;

            goto Exit;
        case SWGUI_MESSAGEEVENT_OK:
            m_bAccepted = 1;
        Exit:
            m_bHasIcon = 0;
            m_bAllowCancel = 1;
            m_bShowButtons = 1;
            ResetButtonMessage();
            SetToBeRemoved(FALSE);
            m_pManager->PopModalPanel();
            m_pManager->PlayGuiSound(CSWGuiManager::GUISOUND_CLICKED_DEFAULT);
            if (m_pCallbackObject != NULL && m_pCallback != 0)
                (m_pCallbackObject->*m_pCallback)(m_pCallbackControl);
            if (m_nStyle != 0)
                g_pAppManager->GetClientExoApp()->SetPausedByCombat(FALSE, 0, FALSE);
            break;
        }
    }
    return CSWGuiPanel::HandleInputEvent(nEvent, nState);
}
#endif
// PC 0x00675BF0 GOG 0x00675990 Xbox 0x0004A9E0
void CSWGuiMessageBox::SetMessageColors(Vector vBorderColor, Vector vTextColor)
{
    m_pBorder->m_cParams.m_vColor = vBorderColor;
#ifdef _XBOX
    m_lblOk.m_cBorder.m_cParams.m_vColor = vBorderColor;
    m_lblCancel.m_cBorder.m_cParams.m_vColor = vBorderColor;
    m_lblRAnalog.m_cBorder.m_cParams.m_vColor = vBorderColor;
#else
    m_btnOk.m_cBorder.m_cParams.m_vColor = vBorderColor;
    m_btnOk.m_cText.m_cParams.SetDefaultColor(vTextColor);
    m_btnCancel.m_cBorder.m_cParams.m_vColor = vBorderColor;
    m_btnCancel.m_cText.m_cParams.SetDefaultColor(vTextColor);
#endif
    m_lblMessage.m_cText.m_cParams.SetColor(vTextColor);
}
// PC 0x00675C70 GOG 0x00675A10 Xbox 0x0004AA40
void CSWGuiMessageBox::UpdateControls()
{
#ifdef _XBOX
    CSWGuiLabel* pA = &m_lblA;
    pA->SetVisible(m_bShowButtons);
    CSWGuiLabel* pOk = &m_lblOk;
    pOk->SetVisible(m_bShowButtons);
    CSWGuiLabel* pB = &m_lblB;
    CSWGuiLabel* pCancel = &m_lblCancel;
    pB->SetVisible(m_bAllowCancel && m_bShowButtons);
    pCancel->SetVisible(m_bAllowCancel && m_bShowButtons);
#else
    CSWGuiButton* pOk = &m_btnOk;
    pOk->SetVisible(m_bShowButtons);
    CSWGuiButton* pCancel = &m_btnCancel;
    pCancel->SetVisible(m_bAllowCancel && m_bShowButtons);
#endif
    CSWGuiLabel* pIcon = &m_lblIcon;
    pIcon->SetVisible(m_bHasIcon);
}
// PC 0x00675CD0 GOG 0x00675A70 Xbox 0x00049D30
void CSWGuiMessageBox::SetMessage(unsigned long nStrRef)
{
    SetMessage(g_pTlkTable->GetSimpleString(nStrRef));
}
// PC 0x00675D00 GOG 0x00675AA0 Xbox 0x0004AAE0
void CSWGuiMessageBox::SetOkButtonMessage(unsigned long nStrRef)
{
#ifdef _XBOX
    m_lblOk.m_cText.m_cParams.SetStrRef(nStrRef);
#else
    m_btnOk.m_cText.m_cParams.SetStrRef(nStrRef);
#endif
}
// PC 0x006799B0 GOG 0x00679750
CSWGuiToolTipPanel::CSWGuiToolTipPanel(CSWGuiManager* pManager)
    : CSWGuiPanel(pManager)
{
    StartLoadFromLayout("tooltip8X6_p");
    InitControl(m_lblToolTip, "tooltip", TRUE);
    StopLoadFromLayout();
}
// PC 0x00675D10 GOG 0x00675AB0 Xbox 0x0004AAF0
void CSWGuiMessageBox::SetCancelButtonMessage(unsigned long nStrRef)
{
#ifdef _XBOX
    m_lblCancel.m_cText.m_cParams.SetStrRef(nStrRef);
#else
    m_btnCancel.m_cText.m_cParams.SetStrRef(nStrRef);
#endif
}
// PC 0x00675D20 GOG 0x00675AC0 Xbox 0x0004AB00
void CSWGuiMessageBox::HideButtons()
{
    m_bHideButtons = 1;
#ifdef _XBOX
    m_lblOk.SetVisible(FALSE);
    m_lblCancel.SetVisible(FALSE);
    m_lblA.SetVisible(FALSE);
    m_lblB.SetVisible(FALSE);
#else
    m_btnOk.SetVisible(FALSE);
    m_btnCancel.SetVisible(FALSE);
#endif
}
// PC 0x00675D40 GOG 0x00675AE0 Xbox 0x0004AB30
void CSWGuiMessageBox::ResetButtonMessage()
{
#ifdef _XBOX
    m_lblOk.SetVisible(TRUE);
    m_lblCancel.SetVisible(TRUE);
    m_lblA.SetVisible(TRUE);
    m_lblB.SetVisible(TRUE);
    m_bHideButtons = 0;
    m_lblOk.m_cText.m_cParams.SetStrRef(1580);
    m_lblCancel.m_cText.m_cParams.SetStrRef(1581);
#else
    CSWGuiButton* pOk = &m_btnOk;
    pOk->SetVisible(TRUE);
    CSWGuiButton* pCancel = &m_btnCancel;
    pCancel->SetVisible(TRUE);
    m_bHideButtons = 0;
    m_btnOk.m_cText.m_cParams.SetStrRef(1580);
    m_btnCancel.m_cText.m_cParams.SetStrRef(1581);
#endif
}
// PC 0x00675D90 GOG 0x00675B30 Xbox 0x0004AB90
void CSWGuiMessageBox::AddMessageLabel()
{
    CSWGuiListBox* pList = &m_lbMessage;
    CSWGuiExtent extent = m_lblMessage.m_cExtent;
    extent.m_nWidth = pList->m_cItemExtent.m_nWidth - 2 * pList->m_nPadding;
    m_lblMessage.SetExtent(extent);
    if (m_lblMessage.m_cText.m_cParams.m_sText.GetLength() > 0)
        extent.m_nHeight = m_lblMessage.m_cText.GetIdealHeight();
    else
        extent.m_nHeight = m_lblMessage.m_cText.GetFontHeight();
    m_lblMessage.SetExtent(extent);
    CSWGuiControl* pControl = &m_lblMessage;
    pList->AddControls(&pControl, 1, FALSE, FALSE, FALSE);
    pList->SetSelectedControl(&m_lblMessage, FALSE);
}
// PC 0x00675E60 GOG 0x00675C00 Xbox 0x00049D60
void CSWGuiMessageBox::SetCallback(CSWGuiObject* pObject,
                                  CSWGuiHandler pHandler,
                                  CSWGuiControl* pControl)
{
    m_pCallbackObject = pObject;
    m_pCallback = pHandler;
    m_pCallbackControl = pControl;
}
// PC 0x00675E80 GOG 0x00675C20 Xbox 0x0004B340
void CSWGuiMessageBox::OnPanelAdded()
{
    if (m_nStyle != 0)
    {
        m_pBorder->m_cParams.SetFillImage("pnl_datapad", FALSE);
    }
    int nClass = g_pAppManager->GetClientExoApp()->GetInputClass();
#ifndef _XBOX
    CSWGuiPanel::OnPanelAdded();
#endif
    m_nPreviousInputClass = -1;
    if (nClass != INPUT_CLASS_GUI)
    {
        m_nPreviousInputClass = nClass;
#ifdef _XBOX
        g_pAppManager->GetClientExoApp()->SetInputClass(INPUT_CLASS_GUI);
#else
        g_pAppManager->GetClientExoApp()->SetInputClass(INPUT_CLASS_GUI, FALSE);
#endif
    }
#ifndef _XBOX
    SetActiveControl(NULL, FALSE);
    SetActiveControl(&m_btnOk, FALSE);
    CSWGuiExtent cExtent = m_cExtent;
    CSWGuiExtent cButtonExtent;
    if (m_bAllowCancel)
    {
        if (m_bFocusOk)
            cButtonExtent = m_btnOk.m_cExtent;
        else
            cButtonExtent = m_btnCancel.m_cExtent;
    }
    else
        cButtonExtent = m_btnOk.m_cExtent;
#ifndef _XBOX
    g_pGuiMan->StoreCurrentMousePosition();
#endif
    int nLeft = cButtonExtent.m_nLeft;
#ifndef _XBOX
    g_pGuiMan->MoveMouseToPosition(
        cExtent.m_nLeft + nLeft + cButtonExtent.m_nWidth / 2,
        cExtent.m_nTop + cButtonExtent.m_nTop + cButtonExtent.m_nHeight / 2);
#endif
#endif
}
// PC 0x00675FC0 GOG 0x00675D60 Xbox 0x0004B3B0
void CSWGuiMessageBox::OnPanelRemoved()
{
#ifndef _XBOX
    CSWGuiPanel::OnPanelRemoved();
#endif
    m_pCallback = 0;
    m_pCallbackObject = NULL;
    m_pCallbackControl = NULL;
    if (m_nStyle != 0)
    {
        m_pBorder->m_cParams.SetFillImage("pnl_datapad", FALSE);
    }
    CSWGuiTextParams* pParams = &m_lblMessage.m_cText.m_cParams;
    pParams->SetAlignment(10);
    pParams->SetFont("dialogfont16x16");
    if (m_nPreviousInputClass >= 0)
#ifdef _XBOX
        g_pAppManager->GetClientExoApp()->SetInputClass(m_nPreviousInputClass);
#else
        g_pAppManager->GetClientExoApp()->SetInputClass(m_nPreviousInputClass, TRUE);
#endif
#ifndef _XBOX
    g_pGuiMan->RestoreOldMousePosition();
#endif
#ifndef _XBOX
    m_bFocusOk = FALSE;
#endif
    if (m_nStyle == 0)
    {
        SetMessageColors(CGuiInGame::COLOR_NEW_GREEN,
                         CGuiInGame::COLOR_NEW_HIGHLIGHT);
    }
    if (m_bPausedGame)
    {
        g_pAppManager->GetClientExoApp()->SetPausedByCombat(FALSE, 0, FALSE);
        m_bPausedGame = FALSE;
    }
}
// PC 0x006760D0 GOG 0x00675E70 Xbox 0x0004B4A0
void CSWGuiControllerLossBox::OnAccept(CSWGuiControl* pControl)
{
    g_pAppManager->GetClientExoApp()->GetInGameGui()->EndControllerPauseState();
}

#ifndef _XBOX
void CSWGuiMessageBox::OnOkButtonPressed(CSWGuiControl* pControl)  // PC 0x006760F0 GOG 0x00675E90
{
    HandleInputEvent(SWGUI_MESSAGEEVENT_OK, m_btnOk.m_bSelected);
}
// PC 0x00676110 GOG 0x00675EB0
void CSWGuiMessageBox::OnCancelButtonPressed(CSWGuiControl* pControl)
{
    HandleInputEvent(SWGUI_MESSAGEEVENT_CANCEL, m_btnCancel.m_bSelected);
}
#endif
// PC 0x00676130 GOG 0x00675ED0 Xbox 0x001A2B40
void CSWGuiStatusSummary::OnPanelRemoved()
{
#ifndef _XBOX
    g_pGuiMan->RestoreOldMousePosition();
#endif
}
// PC 0x00676140 GOG 0x00675EE0 Xbox 0x0004B4C0
void CSWGuiStatusSummary::PlayPendingSounds()
{
    if (m_cStatusSummary.m_bLevelUpSound)
        m_pManager->PlayGuiSound(CSWGuiManager::GUISOUND_LEVEL_UP_NOTIFY);
    if (m_cStatusSummary.m_bNewQuestSound)
        m_pManager->PlayGuiSound(CSWGuiManager::GUISOUND_QUEST_NEW_NOTIFY);
    if (m_cStatusSummary.m_bCompleteSound)
        m_pManager->PlayGuiSound(CSWGuiManager::GUISOUND_QUEST_COMPLETE_NOTIFY);
    CSWCCreature* pCreature = g_pAppManager->GetClientExoApp()->GetSWParty()->GetCharacter(0);
    CSWSCreature* pServerCreature = NULL;
    if (pCreature)
        pServerCreature = pCreature->GetServerCreature();
    if (m_cStatusSummary.m_bDarkAlignSound)
    {
        m_pManager->PlayGuiSound(CSWGuiManager::GUISOUND_DARKSIDE);
        m_cStatusSummary.m_bDarkAlignSound = 0;
        if (pServerCreature && pServerCreature->m_bPlayerCreated)
        {
            CGameEffect* pEffect = new CGameEffect;
            pEffect->m_nType = CSWSEffectListHandler::EFFECT_VISUALEFFECT;
            pEffect->SetInteger(0, VFX_IMP_DARK_SIDE);
            pEffect->m_nSubType = (pEffect->m_nSubType & ~CGameEffect::DURATION_MASK) |
                CGameEffect::DURATION_TYPE_INSTANTANEOUS;
            pEffect->SetCreator(pServerCreature->GetId());
            pServerCreature->ApplyEffect(pEffect);
        }
    }
    if (m_cStatusSummary.m_bLightAlignSound)
    {
        m_pManager->PlayGuiSound(CSWGuiManager::GUISOUND_LIGHTSIDE);
        m_cStatusSummary.m_bLightAlignSound = 0;
        if (pServerCreature && pServerCreature->m_bPlayerCreated)
        {
            CGameEffect* pEffect = new CGameEffect;
            pEffect->m_nType = CSWSEffectListHandler::EFFECT_VISUALEFFECT;
            pEffect->SetInteger(0, VFX_IMP_LIGHT_SIDE);
            pEffect->m_nSubType = (pEffect->m_nSubType & ~CGameEffect::DURATION_MASK) |
                CGameEffect::DURATION_TYPE_INSTANTANEOUS;
            pEffect->SetCreator(pServerCreature->GetId());
            pServerCreature->ApplyEffect(pEffect);
        }
    }
}

// PC 0x00676320 GOG 0x006760C0 Xbox 0x00049D80
void CSWGuiStatusSummary::AddAlignmentShift(char nShift)
{
    if (nShift != 0)
    {
        if (nShift > 0)
            m_cStatusSummary.m_nLightShift += nShift;
        else
            m_cStatusSummary.m_nDarkShift -= nShift;
        if (m_cStatusSummary.m_nLightShift == m_cStatusSummary.m_nDarkShift)
        {
            m_cStatusSummary.m_bDarkAlignSound = 0;
            m_cStatusSummary.m_bLightAlignSound = 0;
            if (!m_cStatusSummary.m_bLevelUpSound && !m_cStatusSummary.m_bNewQuestSound &&
                !m_cStatusSummary.m_bCompleteSound)
                m_cStatusSummary.m_bSoundPending = 0;
        }
        else if (m_cStatusSummary.m_nLightShift > m_cStatusSummary.m_nDarkShift)
        {
            m_cStatusSummary.m_bDarkAlignSound = 0;
            m_cStatusSummary.m_bLightAlignSound = 1;
            m_cStatusSummary.m_bSoundPending = 1;
        }
        else
        {
            m_cStatusSummary.m_bLightAlignSound = 0;
            m_cStatusSummary.m_bDarkAlignSound = 1;
            m_cStatusSummary.m_bSoundPending = 1;
        }
        m_cStatusSummary.m_bDisplaySPending = 1;
    }
}
// PC 0x00676390 GOG 0x00676130 Xbox 0x00049DF0
void CSWGuiStatusSummary::AddCredits(int nCredits)
{
    if (nCredits != 0)
    {
        if ((m_cStatusSummary.m_nCredits > 0 && nCredits < 0) ||
            (m_cStatusSummary.m_nCredits < 0 && nCredits > 0))
        {
            m_cStatusSummary.m_bCreditsNet = 1;
        }
        m_cStatusSummary.m_nCredits += nCredits;
        m_cStatusSummary.m_bDisplaySPending = 1;
    }
}
// PC 0x006763C0 GOG 0x00676160 Xbox 0x00049E20
void CSWGuiStatusSummary::AddInfluenceGained(char nNPC)
{
    m_cStatusSummary.m_nInfluenceGain |= 1 << nNPC;
    m_cStatusSummary.m_bDisplaySPending = 1;
}
// PC 0x006763E0 GOG 0x00676180 Xbox 0x00049E40
void CSWGuiStatusSummary::AddInfluenceLost(char nNPC)
{
    m_cStatusSummary.m_nInfluenceLost |= 1 << nNPC;
    m_cStatusSummary.m_bDisplaySPending = 1;
}
// PC 0x00676400 GOG 0x006761A0 Xbox 0x00049E60
void CSWGuiStatusSummary::AddMaxFPGained(int nForcePoints)
{
    m_cStatusSummary.m_nMaxForcePointsGain += nForcePoints;
    m_cStatusSummary.m_bDisplaySPending = 1;
}
// PC 0x00676420 GOG 0x006761C0 Xbox 0x00049E80
void CSWGuiStatusSummary::AddMaxFPLost(int nForcePoints)
{
    m_cStatusSummary.m_nMaxForcePointsLost += nForcePoints;
    m_cStatusSummary.m_bDisplaySPending = 1;
}
// PC 0x00676440 GOG 0x006761E0 Xbox 0x00049EA0
void CSWGuiStatusSummary::HandleAlignmentMovie()
{
    CExoString sScript("k_align_movie");
    g_pVirtualMachine->RunScript(&sScript, 0, FALSE);
}
// PC 0x006764B0 GOG 0x00676250 Xbox 0x0004B650
void CSWGuiStatusSummary::HandleLevelUpDLG()
{
    CSWSCreature* pCreature = (CSWSCreature*)g_pAppManager->m_pServerExoApp->GetGameObject(
        g_pAppManager->GetServerExoApp()->GetFirstPCObject());
    if (pCreature != NULL && pCreature->m_bPlayerCreated && pCreature->m_pStats->CanLevelUp())
    {
        char bFired = 0;
        {
            CExoString sVariable("000_Level_Dlg_Fired");
            g_pAppManager->GetServerExoApp()->GetGlobalVariableTable()->GetValueNumber(sVariable, bFired);
        }
        if (!bFired)
        {
            {
                CExoString sVariable("000_Level_Dlg_Fired");
                g_pAppManager->GetServerExoApp()->GetGlobalVariableTable()->SetValueNumber(sVariable, 1);
            }
            CExoString sScript("k_level_dlg");
            g_pVirtualMachine->RunScript(&sScript, 0, FALSE);
        }
    }
}
// PC 0x006765F0 GOG 0x00676390
void CSWGuiToolTipPanel::SetToolTipText(const CExoString& sText)
{
    m_lblToolTip.m_cText.m_cParams.SetText(sText);
}

#ifndef _XBOX
void CSWGuiToolTipPanel::PositionToolTip()  // PC 0x00676600 GOG 0x006763A0
{
    CSWGuiExtent cExtent;
    cExtent.m_nHeight = 0;
    cExtent.m_nWidth = 0;
    cExtent.m_nTop = 0;
    cExtent.m_nLeft = 0;

    CSWGuiText* pText = m_lblToolTip.m_cText.m_cParams.m_pText;
    if (pText)
    {
        cExtent = pText->GetIdealWidthAndHeight();
        cExtent.m_nHeight += 8;
        cExtent.m_nWidth += 8;

        int nX = g_pGuiMan->m_nMouseX + 15;
        int nY = g_pGuiMan->m_nMouseY + 15;
        if (nX + cExtent.m_nWidth >= g_nScreenWidth)
        {
            nX = g_nScreenWidth - cExtent.m_nWidth - 2;
        }
        if (nY + cExtent.m_nHeight >= g_nScreenHeight)
        {
            nY = g_nScreenHeight - cExtent.m_nHeight - 2;
        }
        cExtent.m_nTop = nY;
        cExtent.m_nLeft = nX;
        m_lblToolTip.SetExtent(cExtent);
    }
}
// PC 0x006766B0 GOG 0x00676450
void CSWGuiInGameMenu::ShowChangeButtons(BOOL bShow)
{
    m_btnChange2.SetShown(bShow);
    m_btnChange2.SetEnabled(bShow);
    m_btnChange3.SetShown(bShow);
    m_btnChange3.SetEnabled(bShow);
}
#endif
// PC 0x00676710 GOG 0x006764B0 Xbox 0x0004B740
void CSWGuiDeathDisplay::OnPanelAdded()
{
#ifdef _XBOX
    g_pAppManager->GetClientExoApp()->SetInputClass(INPUT_CLASS_GUI);
#else
    g_pAppManager->GetClientExoApp()->SetInputClass(INPUT_CLASS_GUI, FALSE);
    CSWGuiExtent cExtent = m_cExtent;
    cExtent.m_nLeft = g_pAppManager->GetClientExoApp()->GetSWGuiManager()->m_nWidth / 2 -
                      cExtent.m_nWidth / 2;
    cExtent.m_nTop = g_pAppManager->GetClientExoApp()->GetSWGuiManager()->m_nHeight / 2 -
                     cExtent.m_nHeight / 2;
    SetExtent(cExtent);
    g_pAppManager->GetClientExoApp()->ShowMouse(32);
#endif
    g_pAppManager->GetClientExoApp()->SetGuiGameSlow(TRUE);
#ifndef _XBOX
    CSWGuiPanel::OnPanelAdded();
#endif
}
// PC 0x006767D0 GOG 0x00676570 Xbox 0x0004B760
void CSWGuiDeathDisplay::OnPanelRemoved()
{
    g_pAppManager->GetClientExoApp()->SetGuiGameSlow(FALSE);
}
#ifdef _XBOX
void CSWGuiDeathDisplay::Draw(float fDeltaTime)  // Xbox 0x00049EE0
{
    m_fFadeTime -= fDeltaTime;
    CSWGuiPanel::Draw(fDeltaTime);
}
#else
// PC 0x006767E0 GOG 0x00676580
void CSWGuiDeathDisplay::Draw(float fDeltaTime)
{
    m_fFadeTime -= fDeltaTime;
    if (m_fFadeTime < 0.0)
    {
        m_btnLastSave.m_cBorder.m_cParams.m_vColor = CGuiInGame::COLOR_NEW_GREEN;
        m_btnLastSave.m_cText.m_cParams.SetDefaultColor(CGuiInGame::COLOR_NEW_TEXT);
        m_btnLoadGame.m_cBorder.m_cParams.m_vColor = CGuiInGame::COLOR_NEW_GREEN;
        m_btnLoadGame.m_cText.m_cParams.SetDefaultColor(CGuiInGame::COLOR_NEW_TEXT);
        m_btnQuit.m_cBorder.m_cParams.m_vColor = CGuiInGame::COLOR_NEW_GREEN;
        m_btnQuit.m_cText.m_cParams.SetDefaultColor(CGuiInGame::COLOR_NEW_TEXT);
    }
    CSWGuiPanel::Draw(fDeltaTime);
}
#endif
#ifdef _XBOX
void CSWGuiDeathDisplay::HandleInputEvent(int nEvent, int nState)  // Xbox 0x0004FFE0
{
    if (nState != 0)
    {
        switch (nEvent)
        {
        case GUIEVENT_B_BUTTON:
            OnQuitPressed(NULL);
            break;
        case GUIEVENT_X_BUTTON:
            OnLoadGamePressed(NULL);
            break;
        case GUIEVENT_A_BUTTON:
        case GUIEVENT_START_BUTTON:
            OnLastSavePressed(NULL);
            break;
        }
    }
}
#else
// PC 0x006049D0 GOG 0x006049B0
void CSWGuiDeathDisplay::HandleInputEvent(int nEvent, int nState)
{
}
#endif
// PC 0x006768B0 GOG 0x00676650 Xbox 0x0004B770
void CSWGuiDeathDisplay::OnQuitPressed(CSWGuiControl* pControl)
{
    if (m_fFadeTime > 0.0)
        return;
    g_pAppManager->GetClientExoApp()->SetEndGamePending(TRUE, 0.0f, TRUE);
#ifndef _XBOX
    g_pAppManager->GetClientExoApp()->SetGameOver(FALSE);
#endif
    g_pAppManager->GetClientExoApp()->GetInGameGui()->RemoveDeathMessage(1);
}
#ifndef _XBOX
#endif


#ifndef _XBOX
#endif

#ifdef _XBOX
CSWGuiDeathDisplay::CSWGuiDeathDisplay(CSWGuiManager* pManager)  // Xbox 0x0004E790
    : CSWGuiPanel(pManager)
{
    StartLoadFromLayout("gameover_x");
    InitControl(m_lblA, "LBL_A", TRUE);
    InitControl(m_lblB, "LBL_B", TRUE);
    InitControl(m_lblX, "LBL_X", TRUE);
    InitControl(m_lblMessage, "LBL_MESSAGE", TRUE);
    InitControl(m_lblLastSave, "LBL_LASTSAVE", TRUE);
    InitControl(m_lblLoadGame, "LBL_LOADGAME", TRUE);
    InitControl(m_lblQuit, "LBL_QUIT", TRUE);
    StopLoadFromLayout();
    m_fFadeTime = 0.5f;
}
#else
// PC 0x0067AF50 GOG 0x0067AD20
CSWGuiDeathDisplay::CSWGuiDeathDisplay(CSWGuiManager* pManager)
    : CSWGuiPanel(pManager)
{
    StartLoadFromLayout("gameover_p");
    InitControl(m_lblMessage, "LBL_MESSAGE", TRUE);
    InitControl(m_btnLastSave, "BTN_LASTSAVE", TRUE);
    InitControl(m_btnLoadGame, "BTN_LOADGAME", TRUE);
    InitControl(m_btnQuit, "BTN_QUIT", TRUE);
    StopLoadFromLayout();
    m_btnLastSave.AddEvent(GUIEVENT_A_BUTTON, this,
                           (CSWGuiHandler)&CSWGuiDeathDisplay::OnLastSavePressed);
    m_btnLoadGame.AddEvent(GUIEVENT_A_BUTTON, this,
                           (CSWGuiHandler)&CSWGuiDeathDisplay::OnLoadGamePressed);
    m_btnQuit.AddEvent(GUIEVENT_A_BUTTON, this,
                       (CSWGuiHandler)&CSWGuiDeathDisplay::OnQuitPressed);
    m_btnLastSave.m_cBorder.m_cParams.m_vColor = CGuiInGame::DISABLED_TEXT;
    m_btnLastSave.m_cText.m_cParams.SetDefaultColor(CGuiInGame::COLOR_NEW_GREEN);
    m_btnLoadGame.m_cBorder.m_cParams.m_vColor = CGuiInGame::DISABLED_TEXT;
    m_btnLoadGame.m_cText.m_cParams.SetDefaultColor(CGuiInGame::COLOR_NEW_GREEN);
    m_btnQuit.m_cBorder.m_cParams.m_vColor = CGuiInGame::DISABLED_TEXT;
    m_btnQuit.m_cText.m_cParams.SetDefaultColor(CGuiInGame::COLOR_NEW_GREEN);
    m_fFadeTime = 0.5f;
}
#endif
#ifndef _XBOX
static inline void DestroyInGameMenu(CSWGuiInGameMenu* pMenu)
{
    pMenu->CSWGuiInGameMenu::~CSWGuiInGameMenu();
}
#endif
// PC 0x0067B240 GOG 0x0067B010 Xbox 0x00050040
CSWGuiInGameMenu::CSWGuiInGameMenu(CSWGuiManager* pManager)
    : CSWGuiPanel(pManager)
{
#ifdef _XBOX
    StartLoadFromLayout("top_x");
#else
    StartLoadFromLayout("top_p");
#endif
    InitControl(m_LblhEqu, "LBLH_EQU", TRUE);
    InitControl(m_LblhInv, "LBLH_INV", TRUE);
    InitControl(m_LblhCha, "LBLH_CHA", TRUE);
    InitControl(m_LblhMap, "LBLH_MAP", TRUE);
    InitControl(m_LblhAbi, "LBLH_ABI", TRUE);
    InitControl(m_LblhJou, "LBLH_JOU", TRUE);
    InitControl(m_LblhOpt, "LBLH_OPT", TRUE);
    InitControl(m_LblhMsg, "LBLH_MSG", TRUE);
#ifndef _XBOX
    InitControl(m_btnEqu, "BTN_EQU", TRUE); InitControl(m_btnInv, "BTN_INV", TRUE);
    InitControl(m_btnChar, "BTN_CHAR", TRUE); InitControl(m_btnMap, "BTN_MAP", TRUE);
    InitControl(m_btnAbi, "BTN_ABI", TRUE); InitControl(m_btnJou, "BTN_JOU", TRUE);
    InitControl(m_btnOpt, "BTN_OPT", TRUE); InitControl(m_btnMsg, "BTN_MSG", TRUE);
#else
    InitControl(m_lblLeftArrow, "LBL_LEFT_ARROW", TRUE); InitControl(m_lblRightArrow, "LBL_RIGHT_ARROW", TRUE);
    InitControl(m_alblBar[0], "LBL_BAR1", TRUE);
#endif
    InitControl(m_lblTopClass1, "LBL_TOP_CLASS1", TRUE);
    InitControl(m_lblTopClass2, "LBL_TOP_CLASS2", TRUE);
    InitControl(m_lblTopClass1Level, "LBL_TOP_CLASS1LEVEL", TRUE);
    InitControl(m_lblTopClass2Level, "LBL_TOP_CLASS2LEVEL", TRUE);
    InitControl(m_lblCharName, "LBL_CHARNAME", TRUE);
    m_cChar1.Initialize((CSWGuiMainInterface*)this, 1);
#ifndef _XBOX
    InitControl(m_lblChar2, "LBL_CHAR2", TRUE);
    InitControl(m_lblLevelUp2, "LBL_LEVELUP2", TRUE);
    InitControl(m_lblBack2, "LBL_BACK2", TRUE);
    InitControl(m_btnChange2, "BTN_CHANGE2", TRUE);
    InitControl(m_lblChar3, "LBL_CHAR3", TRUE);
    InitControl(m_lblLevelUp3, "LBL_LEVELUP3", TRUE);
    InitControl(m_lblBack3, "LBL_BACK3", TRUE);
    InitControl(m_btnChange3, "BTN_CHANGE3", TRUE);
    InitControl(m_lblSecTitle, "LBL_SECTITLE", TRUE);
#endif
    StopLoadFromLayout();
#ifndef _XBOX
    m_btnChange2.SetFocusable(FALSE);
    m_btnChange2.AddEvent(GUIEVENT_A_BUTTON, this,
        (CSWGuiHandler)&CSWGuiInGameMenu::OnChangeCharacter);
    m_btnChange3.SetFocusable(FALSE);
    m_btnChange3.AddEvent(GUIEVENT_A_BUTTON, this,
        (CSWGuiHandler)&CSWGuiInGameMenu::OnChangeCharacter);
    m_bCharacterChangeDisabled = FALSE;
#endif

    m_LblhEqu.AddEvent(GUIEVENT_LEFT_TRIGGER, this,
        (CSWGuiHandler)&CSWGuiInGameMenu::OnShoulderLeft);
    m_LblhInv.AddEvent(GUIEVENT_LEFT_TRIGGER, this,
        (CSWGuiHandler)&CSWGuiInGameMenu::OnShoulderLeft);
    m_LblhCha.AddEvent(GUIEVENT_LEFT_TRIGGER, this,
        (CSWGuiHandler)&CSWGuiInGameMenu::OnShoulderLeft);
    m_LblhMap.AddEvent(GUIEVENT_LEFT_TRIGGER, this,
        (CSWGuiHandler)&CSWGuiInGameMenu::OnShoulderLeft);
    m_LblhAbi.AddEvent(GUIEVENT_LEFT_TRIGGER, this,
        (CSWGuiHandler)&CSWGuiInGameMenu::OnShoulderLeft);
    m_LblhJou.AddEvent(GUIEVENT_LEFT_TRIGGER, this,
        (CSWGuiHandler)&CSWGuiInGameMenu::OnShoulderLeft);
    m_LblhOpt.AddEvent(GUIEVENT_LEFT_TRIGGER, this,
        (CSWGuiHandler)&CSWGuiInGameMenu::OnShoulderLeft);
    m_LblhMsg.AddEvent(GUIEVENT_LEFT_TRIGGER, this,
        (CSWGuiHandler)&CSWGuiInGameMenu::OnShoulderLeft);
    m_LblhEqu.AddEvent(GUIEVENT_RIGHT_TRIGGER, this,
        (CSWGuiHandler)&CSWGuiInGameMenu::OnShoulderRight);
    m_LblhInv.AddEvent(GUIEVENT_RIGHT_TRIGGER, this,
        (CSWGuiHandler)&CSWGuiInGameMenu::OnShoulderRight);
    m_LblhCha.AddEvent(GUIEVENT_RIGHT_TRIGGER, this,
        (CSWGuiHandler)&CSWGuiInGameMenu::OnShoulderRight);
    m_LblhMap.AddEvent(GUIEVENT_RIGHT_TRIGGER, this,
        (CSWGuiHandler)&CSWGuiInGameMenu::OnShoulderRight);
    m_LblhAbi.AddEvent(GUIEVENT_RIGHT_TRIGGER, this,
        (CSWGuiHandler)&CSWGuiInGameMenu::OnShoulderRight);
    m_LblhJou.AddEvent(GUIEVENT_RIGHT_TRIGGER, this,
        (CSWGuiHandler)&CSWGuiInGameMenu::OnShoulderRight);
    m_LblhOpt.AddEvent(GUIEVENT_RIGHT_TRIGGER, this,
        (CSWGuiHandler)&CSWGuiInGameMenu::OnShoulderRight);
    m_LblhMsg.AddEvent(GUIEVENT_RIGHT_TRIGGER, this,
        (CSWGuiHandler)&CSWGuiInGameMenu::OnShoulderRight);
#ifndef _XBOX
    m_btnEqu.AddEvent(GUIEVENT_A_BUTTON, this,
        (CSWGuiHandler)&CSWGuiInGameMenu::OnEquipButtonPressed);
    m_btnInv.AddEvent(GUIEVENT_A_BUTTON, this,
        (CSWGuiHandler)&CSWGuiInGameMenu::OnInvButtonPressed);
    m_btnChar.AddEvent(GUIEVENT_A_BUTTON, this,
        (CSWGuiHandler)&CSWGuiInGameMenu::OnCharButtonPressed);
    m_btnMap.AddEvent(GUIEVENT_A_BUTTON, this,
        (CSWGuiHandler)&CSWGuiInGameMenu::OnMapButtonPressed);
    m_btnAbi.AddEvent(GUIEVENT_A_BUTTON, this,
        (CSWGuiHandler)&CSWGuiInGameMenu::OnAbiButtonPressed);
    m_btnJou.AddEvent(GUIEVENT_A_BUTTON, this,
        (CSWGuiHandler)&CSWGuiInGameMenu::OnJouButtonPressed);
    m_btnOpt.AddEvent(GUIEVENT_A_BUTTON, this,
        (CSWGuiHandler)&CSWGuiInGameMenu::OnOptButtonPressed);
    m_btnMsg.AddEvent(GUIEVENT_A_BUTTON, this,
        (CSWGuiHandler)&CSWGuiInGameMenu::OnMsgButtonPressed);

    m_btnEqu.SetFocusable(FALSE); m_btnInv.SetFocusable(FALSE);
    m_btnChar.SetFocusable(FALSE); m_btnMap.SetFocusable(FALSE);
    m_btnAbi.SetFocusable(FALSE); m_btnJou.SetFocusable(FALSE);
    m_btnOpt.SetFocusable(FALSE); m_btnMsg.SetFocusable(FALSE);
    SetActiveControl(&m_btnEqu, FALSE);
#else
    SetActiveControl(&m_LblhEqu, FALSE);
#endif
#ifndef _XBOX
    m_btnEqu.SetToolTip(STRREF_TOOLTIP_EQUIP, GUIEVENT_MENU_EQUIPMENT);
    m_btnInv.SetToolTip(STRREF_TOOLTIP_INVENTORY, GUIEVENT_MENU_INVENTORY);
    m_btnChar.SetToolTip(STRREF_TOOLTIP_CHARACTER, GUIEVENT_MENU_CHARACTER);
    m_btnMap.SetToolTip(STRREF_TOOLTIP_MAP, GUIEVENT_MENU_MAP);
    m_btnAbi.SetToolTip(STRREF_TOOLTIP_ABILITIES, GUIEVENT_MENU_ABILITIES);
    m_btnJou.SetToolTip(STRREF_TOOLTIP_JOURNAL, GUIEVENT_MENU_JOURNAL);
    m_btnOpt.SetToolTip(STRREF_TOOLTIP_OPTIONS, GUIEVENT_MENU_OPTIONS);
    m_btnMsg.SetToolTip(STRREF_TOOLTIP_PARTY_SELECTION, GUIEVENT_MENU_MESSAGES);
#endif
    m_nTopMenuOverrideCharacter = -1;
}
#ifndef _XBOX
// PC 0x00679A70 GOG 0x00679810
void CSWGuiInGameMenu::OnChangeCharacter(CSWGuiControl* pControl)
{
    int nDirection = CHANGE_DIRECTION_NEXT;
    if (!pControl->m_bSelected)
        return;
    if (m_bCharacterChangeDisabled)
    {
        CSWGuiMessageBox* pMessageBox =
            g_pAppManager->GetClientExoApp()->GetInGameGui()->m_pMessageBox;
        pMessageBox->SetAllowCancel(FALSE);
        pMessageBox->SetCallback(NULL, NULL, NULL);
        pMessageBox->SetMessage(STRREF_PARTY_ORDER_LOCKED);
        m_pManager->AddPanel(pMessageBox, SWGUI_PANEL_FLAG_PUSH_MODAL, TRUE);
        return;
    }
    if (pControl == &m_btnChange3)
        nDirection = CHANGE_DIRECTION_SECOND;
    if (g_pAppManager->GetClientExoApp()->ChangeCharacterToNextLivingPartyMember(FALSE, FALSE, nDirection))
        m_pManager->PlayGuiSound(CSWGuiManager::GUISOUND_ENTERED_DEFAULT);
    g_pAppManager->GetClientExoApp()->GetInGameGui()->UpdateAbilitiesCharacter();
    g_pAppManager->GetClientExoApp()->GetInGameGui()->UpdateInventory();
}
#endif
// PC 0x0067C060 GOG 0x0067BE30 Xbox 0x00050BB0
void CSWGuiInGameMessages::OnPanelAdded()
{
#ifndef _XBOX
    CSWGuiPanel::OnPanelAdded();
#endif
    g_pAppManager->GetClientExoApp()->GetInGameGui()->UpdateMessageGUI(this);
    int nMessageType = g_pAppManager->GetClientExoApp()->GetInGameGui()->m_nMessageType;
    if (nMessageType == CGuiInGame::MESSAGE_TYPE_DIALOG)
        ShowDialogMessages();
    else if (nMessageType == CGuiInGame::MESSAGE_TYPE_FEEDBACK)
        ShowFeedbackMessages();
    else if (nMessageType == CGuiInGame::MESSAGE_TYPE_COMBAT)
        ShowCombatMessages();
    else if (nMessageType == CGuiInGame::MESSAGE_TYPE_EFFECTS)
        ShowEffects();


    g_pAppManager->GetClientExoApp()->ShowTutorialWindow(TUTORIAL_ENTER_MESSAGES_SCREEN, OBJECT_INVALID,
                                                       OBJECT_INVALID, 0);
}
// PC 0x00679B50 GOG 0x006798F0 Xbox 0x0004B7B0
void CSWGuiDeathDisplay::OnLoadGamePressed(CSWGuiControl* pControl)
{
    if (m_fFadeTime > 0.0)
        return;
    g_pAppManager->GetClientExoApp()->SetGameOver(FALSE);
    g_pAppManager->GetClientExoApp()->SetEndGamePending(FALSE, 0.0f, TRUE);
    g_pAppManager->GetClientExoApp()->SaveOptions();
    CSWGuiSaveLoad* pSaveLoad = new CSWGuiSaveLoad(GetManager(), FALSE, FALSE, TRUE);
    pSaveLoad->SetEndGameMode();
    if (pSaveLoad->m_lEntries.num > 0)
    {
        g_pAppManager->GetClientExoApp()->GetInGameGui()->RemoveDeathMessage(1);
        m_pManager->AddPanel(pSaveLoad, SWGUI_PANEL_FLAG_PUSH_MODAL | SWGUI_PANEL_FLAG_MODAL, TRUE);
    }
    else
    {
#ifdef _XBOX
        pSaveLoad->m_bDeferredRemoval = 0;
        pSaveLoad->m_nExitState = CSWGuiPanel::EXITSTATE_DELETE;
#else
        delete pSaveLoad;
        if (SWGUIINGAME_DEBUG)
        {
            g_pAppManager->GetClientExoApp()->GetInGameGui()->m_pMessageBox->SetAllowCancel(FALSE);
        }
#endif
    }
}
// PC 0x00679C50 GOG 0x00679A00 Xbox 0x0004EA50
void CSWGuiDeathDisplay::OnLastSavePressed(CSWGuiControl* pControl)
{
    if (m_fFadeTime > 0.0)
        return;
    g_pAppManager->GetClientExoApp()->SetGameOver(FALSE);
    g_pAppManager->GetClientExoApp()->SetEndGamePending(FALSE, 0.0f, TRUE);
    g_pAppManager->GetClientExoApp()->SaveOptions();
    CSWGuiSaveLoad* pSaveLoad = new CSWGuiSaveLoad(GetManager(), FALSE, FALSE, TRUE);
    pSaveLoad->SetEndGameMode();
    if (pSaveLoad->m_lEntries.num > 0)
    {
        if (pSaveLoad->LaunchMostRecentSave())
        {
#ifdef _XBOX
            pSaveLoad->m_bDeferredRemoval = 0;
            pSaveLoad->m_nExitState = CSWGuiPanel::EXITSTATE_DELETE;
#else
            delete pSaveLoad;
#endif
            g_pAppManager->GetClientExoApp()->GetInGameGui()->RemoveDeathMessage(0);
        }
        else
        {
#ifdef _XBOX
            pSaveLoad->m_bDeferredRemoval = 0;
            pSaveLoad->m_nExitState = CSWGuiPanel::EXITSTATE_DELETE;
#else
            delete pSaveLoad;
#endif
            CSWGuiMessageBox* pMessageBox =
                g_pAppManager->GetClientExoApp()->GetInGameGui()->m_pMessageBox;
            pMessageBox->SetAllowCancel(FALSE);
            pMessageBox->SetCallback(NULL, 0, NULL);
            pMessageBox->SetMessage(CSWGuiSaveLoad::STRREF_NO_SAVED_GAMES);
            m_pManager->AddPanel(pMessageBox, SWGUI_PANEL_FLAG_PUSH_MODAL, TRUE);
        }
    }
    else
    {
#ifdef _XBOX
        pSaveLoad->m_bDeferredRemoval = 0;
        pSaveLoad->m_nExitState = CSWGuiPanel::EXITSTATE_DELETE;
#else
        delete pSaveLoad;
#endif
    }
}
// PC 0x00679DC0 GOG 0x00679B90 Xbox 0x0004EBD0
CSWGuiMainInterfaceChar::CSWGuiMainInterfaceChar()
{
}
// PC 0x00679E80 GOG 0x00679C50 Xbox 0x0004ECC0
CSWGuiMainInterfaceChar::~CSWGuiMainInterfaceChar()
{
}
// PC 0x0067CA30 GOG 0x0067C800 Xbox 0x00050CA0
void CSWGuiStatusSummary::HandleInputEvent(int nEvent, int nState)
{
    if (nState != 0)
    {
        switch (nEvent)
        {
        case GUIEVENT_A_BUTTON:
        case GUIEVENT_B_BUTTON:
        case GUIEVENT_START_BUTTON:
        case GUIEVENT_BACK_BUTTON:
            SetToBeRemoved(FALSE);
#ifdef _XBOX
            g_pAppManager->GetClientExoApp()->SetInputClass(INPUT_CLASS_GAME);
#else
            g_pAppManager->GetClientExoApp()->SetInputClass(INPUT_CLASS_GAME, TRUE);
#endif
            m_pManager->PlayGuiSound(CSWGuiManager::GUISOUND_CLICKED_DEFAULT);
            HandleAlignmentMovie();
            HandleLevelUpDLG();
            g_pAppManager->GetClientExoApp()->GetInGameGui()->m_aItemsReceived.num = 0;
            if (!m_bWasPaused)
                g_pAppManager->GetClientExoApp()->SetPausedByCombat(FALSE, 0, FALSE);
#ifndef _XBOX
            if (SWGUIINGAME_DEBUG)
            {
                g_pAppManager->GetClientExoApp()->GetInGameGui()->m_pMessagesPanel->ChangeMessageDisplay(NULL);
            }
#endif
            break;
        }
    }
    return CSWGuiPanel::HandleInputEvent(nEvent, nState);
}
#ifndef _XBOX
// PC 0x0067C0F0 GOG 0x0067BEC0
void CSWGuiInGameMessages::ChangeMessageDisplay(CSWGuiControl* pControl)
{
    int nIndex = pControl->m_nIndex;
    if (nIndex == MESSAGE_DISPLAY_DIALOG)
        ShowDialogMessages();
    else if (nIndex == MESSAGE_DISPLAY_FEEDBACK)
        ShowFeedbackMessages();
    else if (nIndex == MESSAGE_DISPLAY_COMBAT)
        ShowCombatMessages();
    else if (nIndex == MESSAGE_DISPLAY_EFFECTS)
        ShowEffects();
}
#endif

///////////////////////////////////////////////////////////////////////////////
//  cpanelhenchmen.cpp
//
//  The followers screen
///////////////////////////////////////////////////////////////////////////////

#include "cpanelhenchmen.h"

#include "cappbase.h"
#include "ccampaign.h"
#include "cguimanager.h"
#include "cguimessagebox.h"
#include "cpanelingameloop.h"
#include "cplayercreature.h"
#include "crules.h"
#include "cstore.h"
#include "cwartlktable.h"
#include "exo2da.h"
#include "../exosound/exosound.h"

extern int g_bKiosk;
static CSoundCue s_cHenchmanCue;

// The henchmen as the panel numbers them: the two forms of the last one are henchmen of their own here
#define HENCHMAN_KANG               1
#define HENCHMAN_WILD_FLOWER_FIRST             7
#define HENCHMAN_WILD_FLOWER_ALTERNATE             8
#define HENCHMAN_STORE              12
#define HENCHMAN_NONE               255

#define HENCHMAN_STATE_AVAILABLE    1

#define HENCHMAN_MODE_TYPE_BOTH     0
#define HENCHMAN_MODE_TYPE_SUPPORT  1
#define HENCHMAN_MODE_TYPE_ATTACK   2

// The two events that scroll the text of the follower as the right stick does
#define GUIEVENT_SCROLL_TEXT_UP     3
#define GUIEVENT_SCROLL_TEXT_DOWN   4

#define HENCHMEN_MODES_TITLE        7
#define HENCHMEN_STATES_MESSAGE     2

#define STRREF_HELP_ATTACK          130273
#define STRREF_HELP_SUPPORT         130274
#define STRREF_HELP_SELECT_FOLLOWER 130275
#define STRREF_HELP_BACK            88618
#define STRREF_EXIT                 115254
#define STRREF_TACTIC               109454
#define STRREF_FOLLOWER_UNKNOWN     107081
#define STRREF_SWITCH_IN_COMBAT     97960
#define STRREF_DISABLED_IN_DEMO     117002
#define STRREF_KANG_NOT_A_WARRIOR   110164
#define STRREF_FOLLOWER_LOCKED      75014

// PC 0x00552750
void CPanelHenchmen::OnRightUp(CGuiControl* pControl, long nParam)
{
    m_lbDesc.HandleInputEvent(GUIEVENT_UP, nParam);
}

// PC 0x00552770
void CPanelHenchmen::OnRightDown(CGuiControl* pControl, long nParam)
{
    m_lbDesc.HandleInputEvent(GUIEVENT_DOWN, nParam);
}

// PC 0x00552790
void CPanelHenchmen::SetupPortraits()
{
    CPlayerCreature* pPlayer = g_pAppBase->GetCampaign()->GetPlayerCreature();
    if (pPlayer != NULL)
    {
        CResRef cPortrait;
        int nIndex = -1;
        C2DA* pHenchmen = g_pRules->m_p2DArrays->Get2DA(TWODA_HENCHMEN);
        for (int nHenchman = 0; nHenchman < PLAYER_NUM_HENCHMEN; nHenchman++)
        {
            pHenchmen->GetINTEntry(nHenchman, "GUIIndex", &nIndex);
            if (nIndex != -1)
            {
                cPortrait = pPlayer->GetHenchmanPortrait(nHenchman, 0);
                m_btnHenchman[nIndex].m_cBorder.m_cParams.SetFillImage(cPortrait);
                m_btnHenchman[nIndex].m_cHilite.m_cParams.SetFillImage(cPortrait);
            }
        }
    }
}

// PC 0x005528E0
void CPanelHenchmen::UpdateSelectedLabel()
{
    CGuiExtent cExtent;
    unsigned char nHenchman = g_pAppBase->GetCampaign()->GetPlayerCreature()->m_nCurrentHenchman;
    if (nHenchman == HENCHMAN_NONE)
    {
        cExtent = m_btnNoHenchman.m_cExtent;
    }
    else
    {
        if (nHenchman == HENCHMAN_WILD_FLOWER)
        {
            if (g_pAppBase->GetCampaign()->GetPlayerCreature()->GetCurrentHenchmanSubtype() == 0)
            {
                nHenchman = HENCHMAN_WILD_FLOWER_FIRST;
            }
            else
            {
                nHenchman = HENCHMAN_WILD_FLOWER_ALTERNATE;
            }
        }
        int nIndex = -1;
        C2DA* pHenchmen = g_pRules->m_p2DArrays->Get2DA(TWODA_HENCHMEN);
        pHenchmen->GetINTEntry(nHenchman, "GUIIndex", &nIndex);
        cExtent = m_btnHenchman[nIndex].m_cExtent;
    }
    int nBorder = m_lblSelect.m_cBorder.m_cParams.GetBorderDim();
    cExtent.m_nLeft -= nBorder;
    cExtent.m_nTop -= nBorder;
    cExtent.m_nWidth += nBorder * 2;
    cExtent.m_nHeight += nBorder * 2;
    m_lblSelect.SetExtent(cExtent);
}

// PC 0x00552A60
void CPanelHenchmen::SetDescription(int nHenchman)
{
    m_lbDesc.ClearItems();
    CPlayerCreature* pPlayer = g_pAppBase->GetCampaign()->GetPlayerCreature();
    if (pPlayer != NULL)
    {
        if (nHenchman == HENCHMAN_WILD_FLOWER)
        {
            nHenchman = pPlayer->GetCurrentHenchmanSubtype() ? HENCHMAN_WILD_FLOWER_ALTERNATE : HENCHMAN_WILD_FLOWER_FIRST;
        }
        CGuiLabel* pProto = m_lbDesc.m_pProtoItem->AsLabel();
        CGuiLabel* pLabel = new CGuiLabel;
        pLabel->Initialize(pProto->m_cExtent, pProto);
        if (pPlayer->GetHenchmanState(nHenchman, 0) == 0)
        {
            if (g_bKiosk)
            {
                pLabel->m_cText.SetStrRef(STRREF_FOLLOWER_UNKNOWN);
            }
            else
            {
                pLabel->m_cText.m_cParams.SetText("");
            }
        }
        else
        {
            pLabel->m_cText.SetStrRef(pPlayer->GetHenchmanDecription(nHenchman));
        }
        CGuiExtent cExtent = pLabel->m_cExtent;
        cExtent.m_nHeight = pLabel->m_cText.GetIdealHeight(-1);
        pLabel->SetExtent(cExtent);
        m_lbDesc.AddControls((CGuiControl**)&pLabel, 1, TRUE, FALSE, FALSE, TRUE);
        m_lbDesc.SetItemsOversized(cExtent.m_nHeight > m_lbDesc.m_cExtent.m_nHeight);
    }
}

// PC 0x00552C50
void CPanelHenchmen::ChangePanelHenchIdToConvolutedGameHenchIdAndSubId(int nPanelHenchman, int* pHenchman, int* pSubtype)
{
    if (pHenchman != NULL && pSubtype != NULL)
    {
        if (nPanelHenchman == HENCHMAN_WILD_FLOWER_FIRST)
        {
            *pHenchman = HENCHMAN_WILD_FLOWER;
            *pSubtype = 0;
        }
        else if (nPanelHenchman == HENCHMAN_WILD_FLOWER_ALTERNATE)
        {
            *pHenchman = HENCHMAN_WILD_FLOWER;
            *pSubtype = 1;
        }
        else if (nPanelHenchman == HENCHMAN_WILD_FLOWER)
        {
            *pHenchman = nPanelHenchman;
            *pSubtype = g_pAppBase->GetCampaign()->GetPlayerCreature()->GetCurrentHenchmanSubtype();
        }
        else
        {
            *pHenchman = nPanelHenchman;
            *pSubtype = 0;
        }
    }
}

// PC 0x00552CD0
BOOL CPanelHenchmen::CanChangeCombatMode(int nPanelHenchman)
{
    BOOL bCanChange = TRUE;
    int nHenchman;
    int nSubtype;
    ChangePanelHenchIdToConvolutedGameHenchIdAndSubId(nPanelHenchman, &nHenchman, &nSubtype);
    CPlayerCreature* pPlayer = g_pAppBase->GetCampaign()->GetPlayerCreature();
    if (pPlayer->GetHenchmanState(nHenchman, nSubtype) != HENCHMAN_STATE_AVAILABLE ||
        nPanelHenchman == HENCHMAN_KANG || nPanelHenchman == HENCHMAN_STORE ||
        pPlayer->GetHenchmanCombatModeType(nHenchman) == HENCHMAN_MODE_TYPE_SUPPORT ||
        pPlayer->GetHenchmanCombatModeType(nHenchman) == HENCHMAN_MODE_TYPE_ATTACK)
    {
        bCanChange = FALSE;
    }
    else
    {
        CCreature* pHenchman = pPlayer->GetHenchmanObject(nPanelHenchman);
        if (pHenchman != NULL && pHenchman->GetIsStunnedOrKnockedDown())
        {
            bCanChange = FALSE;
        }
    }
    return bCanChange;
}

// PC 0x00552D70
void CPanelHenchmen::OnPageUp(CGuiControl* pControl, long nParam)
{
    m_bPassInputToControl = FALSE;
    m_lbDesc.HandleInputEvent(GUIEVENT_PAGE_UP, nParam);
}

// PC 0x00552D90
void CPanelHenchmen::OnPageDown(CGuiControl* pControl, long nParam)
{
    m_bPassInputToControl = FALSE;
    m_lbDesc.HandleInputEvent(GUIEVENT_PAGE_DOWN, nParam);
}

// PC 0x00552DB0
void CPanelHenchmen::UpdateCombatModeLabel(int nPanelHenchman)
{
    CPlayerCreature* pPlayer = g_pAppBase->GetCampaign()->GetPlayerCreature();
    if (pPlayer != NULL)
    {
        int nHenchman = pPlayer->m_nCurrentHenchman;
        if (nHenchman == HENCHMAN_WILD_FLOWER)
        {
            nHenchman = pPlayer->GetCurrentHenchmanSubtype() ? HENCHMAN_WILD_FLOWER_ALTERNATE : HENCHMAN_WILD_FLOWER_FIRST;
        }
        int bCanChange = TRUE;
        int bAvailable = TRUE;
        bCanChange &= pPlayer->GetHenchmanState(nHenchman, 0) == HENCHMAN_STATE_AVAILABLE;
        bAvailable &= pPlayer->GetHenchmanState(nHenchman, 0) == HENCHMAN_STATE_AVAILABLE;
        CGuiControl* pActiveControl = m_pActiveControl;
        if (bCanChange && !pPlayer->m_bLevelUpDisabled)
        {
            if (pPlayer->GetHenchmanCombatModeType(nHenchman) != HENCHMAN_MODE_TYPE_ATTACK &&
                pPlayer->GetHenchmanCombatModeType(nHenchman) != HENCHMAN_MODE_TYPE_BOTH)
            {
                m_btnAttack.m_cEventScheduler.AddEventFade(m_btnAttack.GetAlpha(), 0.3f, 0.05f, 0.5f, 0.0f, GUI_EVENT_TYPE_APPEND);
                m_btnAttack.m_bIgnoreMouse = TRUE;
                m_btnAttack.m_bMouseClicks = FALSE;
                m_btnAttack.m_bHilightOnOver = FALSE;
                m_btnAttack.m_bSelectable = FALSE;
            }
            else
            {
                m_btnAttack.m_cEventScheduler.AddEventFade(m_btnAttack.GetAlpha(), 1.0f, 0.05f, 0.5f, 0.0f, GUI_EVENT_TYPE_APPEND);
                m_btnAttack.m_bIgnoreMouse = FALSE;
                m_btnAttack.m_bMouseClicks = TRUE;
                m_btnAttack.m_bIgnoreMouse = FALSE;
                m_btnAttack.m_bHilightOnOver = TRUE;
                m_btnAttack.m_bSelectable = FALSE;
            }
            if (pPlayer->GetHenchmanCombatModeType(nHenchman) != HENCHMAN_MODE_TYPE_SUPPORT &&
                pPlayer->GetHenchmanCombatModeType(nHenchman) != HENCHMAN_MODE_TYPE_BOTH)
            {
                m_btnSupport.m_cEventScheduler.AddEventFade(m_btnSupport.GetAlpha(), 0.3f, 0.05f, 0.5f, 0.0f, GUI_EVENT_TYPE_APPEND);
                m_btnSupport.m_bIgnoreMouse = TRUE;
                m_btnSupport.m_bMouseClicks = FALSE;
                m_btnSupport.m_bHilightOnOver = FALSE;
                m_btnSupport.m_bSelectable = FALSE;
            }
            else
            {
                m_btnSupport.m_cEventScheduler.AddEventFade(m_btnSupport.GetAlpha(), 1.0f, 0.05f, 0.5f, 0.0f, GUI_EVENT_TYPE_APPEND);
                m_btnSupport.m_bIgnoreMouse = FALSE;
                m_btnSupport.m_bMouseClicks = TRUE;
                m_btnSupport.m_bIgnoreMouse = FALSE;
                m_btnSupport.m_bHilightOnOver = TRUE;
                m_btnSupport.m_bSelectable = FALSE;
            }
        }
        else
        {
            m_btnAttack.m_cEventScheduler.AddEventFade(m_btnAttack.GetAlpha(), 0.3f, 0.05f, 0.5f, 0.0f, GUI_EVENT_TYPE_APPEND);
            m_btnAttack.m_bIgnoreMouse = TRUE;
            m_btnAttack.m_bMouseClicks = FALSE;
            m_btnAttack.m_bHilightOnOver = FALSE;
            m_btnAttack.m_bSelectable = FALSE;
            m_btnSupport.m_cEventScheduler.AddEventFade(m_btnSupport.GetAlpha(), 0.3f, 0.05f, 0.5f, 0.0f, GUI_EVENT_TYPE_APPEND);
            m_btnSupport.m_bIgnoreMouse = TRUE;
            m_btnSupport.m_bMouseClicks = FALSE;
            m_btnSupport.m_bHilightOnOver = FALSE;
            m_btnSupport.m_bSelectable = FALSE;
        }
        if (bAvailable)
        {
            int nCombatMode = pPlayer->GetHenchmanCombatMode(nHenchman);
            C2DA* pModes = g_pRules->m_p2DArrays->Get2DA(TWODA_COMBATMODES);
            int nTitle = pModes->GetINTEntry(nCombatMode, HENCHMEN_MODES_TITLE);
            CExoString sMode = g_pAppBase->GetTlkTable()->GetSimpleString(STRREF_TACTIC, TRUE, FALSE) + g_pAppBase->GetTlkTable()->GetSimpleString(nTitle, TRUE, FALSE);
            m_lblMode.m_bEnabled = TRUE;
            m_lblMode.m_cText.m_cParams.SetText(sMode);
        }
        else
        {
            m_lblMode.m_bEnabled = FALSE;
        }
        SetDescription(pActiveControl == &m_btnBack ? nHenchman : nPanelHenchman);
    }
}

// PC 0x00553150
void CPanelHenchmen::OnHenchModeChange(CGuiControl* pControl, long nParam)
{
    CPlayerCreature* pPlayer = g_pAppBase->GetCampaign()->GetPlayerCreature();
    int nPanelHenchman = 0;
    if (pPlayer != NULL)
    {
        nPanelHenchman = pPlayer->m_nCurrentHenchman;
        if (nPanelHenchman == HENCHMAN_WILD_FLOWER)
        {
            nPanelHenchman = pPlayer->GetCurrentHenchmanSubtype() ? HENCHMAN_WILD_FLOWER_ALTERNATE : HENCHMAN_WILD_FLOWER_FIRST;
        }
    }
    if (CanChangeCombatMode(nPanelHenchman) && (nParam == 1 || nParam == (long)&CGuiManager::m_MouseInfo))
    {
        int nHenchman;
        int nSubtype;
        ChangePanelHenchIdToConvolutedGameHenchIdAndSubId(nPanelHenchman, &nHenchman, &nSubtype);
        if (pPlayer->GetHenchmanState(nHenchman, nSubtype) == HENCHMAN_STATE_AVAILABLE)
        {
            pPlayer->SetHenchmanCombatMode(nPanelHenchman, pControl != &m_btnAttack);
            UpdateCombatModeLabel(nPanelHenchman);
        }
    }
}

// PC 0x00553210
void CPanelHenchmen::OnEnter(CGuiControl* pControl, long nParam)
{
    if (pControl != NULL)
    {
        CPlayerCreature* pPlayer = g_pAppBase->GetCampaign()->GetPlayerCreature();
        if (pPlayer != NULL)
        {
            int nHenchman;
            if (pControl != &m_btnAttack && pControl != &m_btnSupport)
            {
                nHenchman = pControl->m_nUserData;
            }
            else
            {
                nHenchman = pPlayer->m_nCurrentHenchman;
            }
            UpdateCombatModeLabel(nHenchman);
            if (pControl == &m_btnAttack)
            {
                m_pManager->AsWarriorsManager()->SetHelpBarText(STRREF_HELP_ATTACK);
            }
            else if (pControl == &m_btnSupport)
            {
                m_pManager->AsWarriorsManager()->SetHelpBarText(STRREF_HELP_SUPPORT);
            }
            else if (pControl == &m_btnBack)
            {
                m_pManager->AsWarriorsManager()->SetHelpBarText(STRREF_HELP_BACK);
            }
            else
            {
                m_pManager->AsWarriorsManager()->SetHelpBarText(STRREF_HELP_SELECT_FOLLOWER);
            }
        }
    }
}

// PC 0x005532E0
void CPanelHenchmen::OnSelect(CGuiControl* pControl, long nParam)
{
    if (pControl != NULL)
    {
        CPlayerCreature* pPlayer = g_pAppBase->GetCampaign()->GetPlayerCreature();
        if (pPlayer != NULL && (nParam == 1 || nParam == (long)&CGuiManager::m_MouseInfo))
        {
            CCreature* pCurrent = pPlayer->GetHenchmanObject(pPlayer->m_nCurrentHenchman);
            if (pPlayer->m_nCombatState != 0 || (pCurrent != NULL && pCurrent->m_nCombatState != 0))
            {
                m_pManager->AsWarriorsManager()->NewPanel(PANEL_CONFIRMATION, 0);
                CPanelConfirmation* pPanel = m_pManager->AsWarriorsManager()->GetConfirmation();
                pPanel->SetTextLabel(STRREF_SWITCH_IN_COMBAT);
                pPanel->HideCancelButton(TRUE);
                return;
            }
            if (g_bKiosk)
            {
                m_pManager->AsWarriorsManager()->NewPanel(PANEL_CONFIRMATION, 0);
                CPanelConfirmation* pPanel = m_pManager->AsWarriorsManager()->GetConfirmation();
                pPanel->SetTextLabel(STRREF_DISABLED_IN_DEMO);
                pPanel->HideCancelButton(TRUE);
                return;
            }
            int nHenchman = pControl->m_nUserData;
            int nSubtype = 0;
            ChangePanelHenchIdToConvolutedGameHenchIdAndSubId(nHenchman, &nHenchman, &nSubtype);
            unsigned char nCurrentHenchman = pPlayer->m_nCurrentHenchman;
            if ((unsigned char)nHenchman == nCurrentHenchman && (unsigned char)nSubtype == pPlayer->GetCurrentHenchmanSubtype())
            {
                return;
            }
            BOOL bChange = (unsigned char)nHenchman != nCurrentHenchman || (unsigned char)nSubtype != pPlayer->GetCurrentHenchmanSubtype();
            int nState = nHenchman != -1;
            if (bChange && pPlayer->GetHenchmanState(nHenchman, nSubtype) == nState && !pPlayer->IsCurrentHenchmanLocked() ||
                nHenchman == HENCHMAN_STORE && pPlayer->GetHenchmanState(HENCHMAN_STORE, nSubtype) != 0)
            {
                if (nHenchman == HENCHMAN_STORE)
                {
                    CObjectId oidStore = g_pAppBase->GetCampaign()->FindObjectInTagLookup(HENCHMAN_STORE_COPY_TAG, 0, 0);
                    CGameObject* pStore = g_pAppBase->GetCampaign()->GetGameObject(oidStore);
                    if (pStore != NULL && pStore->IsActive())
                    {
                        ((CStore*)pStore)->OpenStore();
                    }
                }
                else if (nHenchman == HENCHMAN_KANG)
                {
                    m_pManager->AsWarriorsManager()->NewPanel(PANEL_CONFIRMATION, 0);
                    CPanelConfirmation* pPanel = m_pManager->AsWarriorsManager()->GetConfirmation();
                    pPanel->SetTextLabel(STRREF_KANG_NOT_A_WARRIOR);
                    pPanel->HideCancelButton(TRUE);
                }
                else
                {
                    CCreature* pHenchman = pPlayer->GetHenchmanObject(pPlayer->m_nCurrentHenchman);
                    CExoString sWaypoint("wp_base");
                    CExoString sTag;
                    if (pHenchman != NULL)
                    {
                        sTag = pHenchman->m_sTag;
                        sWaypoint = sWaypoint + sTag.SubString(sTag.FindReverse('_'), -1);
                        CObjectId oidWaypoint = g_pAppBase->GetCampaign()->FindObjectInTagLookup(sWaypoint, 0, 0);
                        if (oidWaypoint.IsValid())
                        {
                            if (g_pAppBase->GetCampaign()->GetGameObject(oidWaypoint)->AsCWaypoint() != NULL)
                            {
                                pPlayer->SetCurrentlySelectedHenchman(HENCHMAN_NONE, 0, g_pAppBase->GetCampaign()->FindObjectInTagLookup(sWaypoint, 0, 0), g_pAppBase->GetCampaign()->GetPlayerCreature()->m_oidSelf, FALSE);
                            }
                        }
                    }
                    g_pAppBase->SetGamePaused(FALSE, FALSE);
                    pPlayer->SetCurrentlySelectedHenchman(nHenchman, nSubtype, CObjectId::INVALID_ID, g_pAppBase->GetCampaign()->GetPlayerCreature()->m_oidSelf, TRUE);
                    g_pAppBase->SetGamePaused(TRUE, FALSE);
                    SetDescription(pControl->m_nUserData);
                    UpdateSelectedLabel();
                    UpdateCombatModeLabel(pControl->m_nUserData);
                    g_pAppBase->GetCampaign()->GetPlayerCreature()->ClearPassiveSelection(TRUE);
                }
                s_cHenchmanCue.Stop(TRUE);
                g_pExoSound->Play2DCue(&s_cHenchmanCue, pPlayer->GetHenchmanQuote(nHenchman, nSubtype), (unsigned int)-1, FALSE, FALSE);
            }
            else
            {
                unsigned int nStrRef;
                if (pPlayer->IsCurrentHenchmanLocked())
                {
                    nStrRef = STRREF_FOLLOWER_LOCKED;
                }
                else
                {
                    int nState = pPlayer->GetHenchmanState(nHenchman, nSubtype);
                    nStrRef = g_pRules->m_p2DArrays->Get2DA(TWODA_HENCHSTATES)->GetINTEntry(nState, HENCHMEN_STATES_MESSAGE);
                }
                m_pManager->AsWarriorsManager()->NewPanel(PANEL_CONFIRMATION, 0);
                CPanelConfirmation* pPanel = m_pManager->AsWarriorsManager()->GetConfirmation();
                pPanel->SetTextLabel(nStrRef);
                pPanel->HideCancelButton(TRUE);
            }
        }
    }
}

// PC 0x00553810
CPanelHenchmen::CPanelHenchmen(CManagerWarriors* pManager)
    : CGuiPanel(pManager)
{
    StartLoadFromLayout("lti_henchmen");
    InitControl(m_btnAttack, "ButtonAttack", TRUE);
    m_btnAttack.AddEvent(GUIEVENT_ACTIVATE, this, (PFNGUIEVENT)&CPanelHenchmen::OnHenchModeChange);
    m_btnAttack.AddEvent(GUIEVENT_SELECT, this, (PFNGUIEVENT)&CPanelHenchmen::OnHenchModeChange);
    m_btnAttack.AddEvent(GUIEVENT_ACTIVE_ON, this, (PFNGUIEVENT)&CPanelHenchmen::OnEnter);
    InitControl(m_btnSupport, "ButtonSupport", TRUE);
    m_btnSupport.AddEvent(GUIEVENT_ACTIVATE, this, (PFNGUIEVENT)&CPanelHenchmen::OnHenchModeChange);
    m_btnSupport.AddEvent(GUIEVENT_SELECT, this, (PFNGUIEVENT)&CPanelHenchmen::OnHenchModeChange);
    m_btnSupport.AddEvent(GUIEVENT_ACTIVE_ON, this, (PFNGUIEVENT)&CPanelHenchmen::OnEnter);
    InitControl(m_btnBack, "ButtonBack", TRUE);
    if (g_pAppBase->GetGuiManager()->m_bGameSceneSaved)
    {
        CGuiButton* pButton = m_btnBack.AsButton();
        pButton->m_cText.m_cParams.SetStrRef(STRREF_EXIT);
    }
    m_btnBack.AddEvent(GUIEVENT_ACTIVATE, pManager->GetPanel(PANEL_IN_GAME_LOOP), (PFNGUIEVENT)&CPanelInGameLoop::OnBackButton);
    m_btnBack.AddEvent(GUIEVENT_SELECT, pManager->GetPanel(PANEL_IN_GAME_LOOP), (PFNGUIEVENT)&CPanelInGameLoop::OnBackButton);
    m_btnBack.AddEvent(GUIEVENT_ACTIVE_ON, this, (PFNGUIEVENT)&CPanelHenchmen::OnEnter);
    AddEvent(GUIEVENT_BACK, pManager->GetPanel(PANEL_IN_GAME_LOOP), (PFNGUIEVENT)&CPanelInGameLoop::OnBackButton);
    AddEvent(GUIEVENT_MOUSE_MIDDLE_DOWN, pManager->GetPanel(PANEL_IN_GAME_LOOP), (PFNGUIEVENT)&CPanelInGameLoop::OnBackButton);
    AddEvent(GUIEVENT_PAGE_UP, this, (PFNGUIEVENT)&CPanelHenchmen::OnPageUp);
    AddEvent(GUIEVENT_PAGE_DOWN, this, (PFNGUIEVENT)&CPanelHenchmen::OnPageDown);
    m_pManager->AsWarriorsManager()->SetHelpBarText(STRREF_HELP_SELECT_FOLLOWER);
    InitControl(m_lblSelect, "lSelect", TRUE);
    InitControl(m_lblMode, "lMode", TRUE);
    InitControl(m_lblLegend, "Llegend", TRUE);
    InitControl(m_lblHen, "Lhen", TRUE);
    InitControl(m_lbDesc, "lbDesc", TRUE);
    m_lbDesc.m_fAutoScrollRepeat = 0.01f;
    m_lbDesc.m_fAutoScrollDelay = 0.01f;
    m_lbDesc.m_fAutoScrollStartSpeed = 1000.0f;
    m_lbDesc.m_fAutoScrollSpeed = 1000.0f;
    AddEvent(GUIEVENT_SCROLL_TEXT_UP, this, (PFNGUIEVENT)&CPanelHenchmen::OnRightUp);
    AddEvent(GUIEVENT_SCROLL_TEXT_DOWN, this, (PFNGUIEVENT)&CPanelHenchmen::OnRightDown);
    m_lblSelect.m_bIgnoreMouse = TRUE;
    m_lblSelect.m_bMouseClicks = FALSE;
    m_lblSelect.m_bHilightOnOver = FALSE;
    m_lblSelect.m_bSelectable = FALSE;
    CExoString sButton("_ButtonHench");
    CExoString sName;
    CPlayerCreature* pPlayer = g_pAppBase->GetCampaign()->GetPlayerCreature();
    int nCurrentHenchman;
    if (pPlayer != NULL)
    {
        nCurrentHenchman = pPlayer->m_nCurrentHenchman;
        if (nCurrentHenchman > PLAYER_NUM_HENCHMEN)
        {
            nCurrentHenchman = 0;
            m_btnAttack.m_cEventScheduler.AddEventFade(1.0f, 0.3f, 0.1f, 0.5f, 0.0f, GUI_EVENT_TYPE_APPEND);
            m_btnAttack.m_bIgnoreMouse = TRUE;
            m_btnAttack.m_bMouseClicks = FALSE;
            m_btnAttack.m_bHilightOnOver = FALSE;
            m_btnAttack.m_bSelectable = FALSE;
            m_btnSupport.m_cEventScheduler.AddEventFade(1.0f, 0.3f, 0.1f, 0.5f, 0.0f, GUI_EVENT_TYPE_APPEND);
            m_btnSupport.m_bIgnoreMouse = TRUE;
            m_btnSupport.m_bMouseClicks = FALSE;
            m_btnSupport.m_bHilightOnOver = FALSE;
            m_btnSupport.m_bSelectable = FALSE;
        }
    }
    else
    {
        nCurrentHenchman = 0;
    }
    int nIndex = -1;
    C2DA* pHenchmen = g_pRules->m_p2DArrays->Get2DA(TWODA_HENCHMEN);
    for (int nHenchman = 0; nHenchman < PLAYER_NUM_HENCHMEN; nHenchman++)
    {
        pHenchmen->GetINTEntry(nHenchman, "GUIIndex", &nIndex);
        if (nIndex != -1)
        {
            sName = CExoString(nIndex + 1) + sButton;
            InitControl(m_btnHenchman[nIndex], sName, TRUE);
            m_btnHenchman[nIndex].m_nUserData = nHenchman;
            m_btnHenchman[nIndex].AddEvent(GUIEVENT_ACTIVE_ON, this, (PFNGUIEVENT)&CPanelHenchmen::OnEnter);
            m_btnHenchman[nIndex].AddEvent(GUIEVENT_ACTIVATE, this, (PFNGUIEVENT)&CPanelHenchmen::OnSelect);
            m_btnHenchman[nIndex].AddEvent(GUIEVENT_SELECT, this, (PFNGUIEVENT)&CPanelHenchmen::OnSelect);
            m_btnHenchman[nIndex].AddEvent(GUIEVENT_ACTIVE_ON, this, (PFNGUIEVENT)&CPanelHenchmen::OnEnter);
        }
    }
    AddEvent(GUIEVENT_RSTICK_DOWN, this, (PFNGUIEVENT)&CPanelHenchmen::OnRightDown);
    AddEvent(GUIEVENT_RSTICK_UP, this, (PFNGUIEVENT)&CPanelHenchmen::OnRightUp);
    StopLoadFromLayout();
    SetupPortraits();
    if (nCurrentHenchman == HENCHMAN_WILD_FLOWER && pPlayer != NULL)
    {
        nCurrentHenchman = pPlayer->GetCurrentHenchmanSubtype() ? HENCHMAN_WILD_FLOWER_ALTERNATE : HENCHMAN_WILD_FLOWER_FIRST;
    }
    pHenchmen->GetINTEntry(nCurrentHenchman, "GUIIndex", &nIndex);
    if (nIndex >= 0)
    {
        SetActiveControl(&m_btnHenchman[nIndex], FALSE);
    }
    SetDescription(nCurrentHenchman);
    UpdateSelectedLabel();
    if (pPlayer->m_bLevelUpDisabled)
    {
        m_btnAttack.m_cEventScheduler.AddEventFade(1.0f, 0.3f, 0.1f, 0.5f, 0.0f, GUI_EVENT_TYPE_APPEND);
        m_btnAttack.m_bIgnoreMouse = TRUE;
        m_btnAttack.m_bMouseClicks = FALSE;
        m_btnAttack.m_bHilightOnOver = FALSE;
        m_btnAttack.m_bSelectable = FALSE;
        m_btnSupport.m_cEventScheduler.AddEventFade(1.0f, 0.3f, 0.1f, 0.5f, 0.0f, GUI_EVENT_TYPE_APPEND);
        m_btnSupport.m_bIgnoreMouse = TRUE;
        m_btnSupport.m_bMouseClicks = FALSE;
        m_btnSupport.m_bHilightOnOver = FALSE;
        m_btnSupport.m_bSelectable = FALSE;
        for (int nButton = 0; nButton < PLAYER_NUM_HENCHMEN; nButton++)
        {
            m_btnHenchman[nButton].m_cEventScheduler.AddEventFade(1.0f, 0.3f, 0.1f, 0.5f, 0.0f, GUI_EVENT_TYPE_APPEND);
        }
    }
}

#include "appmanager.h"
#include "clientexoapp.h"
#include "serverexoapp.h"
#include "partytables.h"
#include "swparty.h"
#include "nwsobject.h"
#include "nwscreaturestats.h"
#include "exotlktable.h"
#include "nwsmodule.h"
#include "nwsarea.h"
#include "serverexoappinternal.h"
#include "pathfindinfo.h"
#include "nwscript.h"
#include "swguipartyselection.h"
#include "guiingame.h"
#include "nwccreature.h"
// PC 0x006BE310  Xbox 0x000F2A90
void CSWGuiPartySelection::SetForcedNPC(int nFirstNPC, int nSecondNPC)
{
    if (nFirstNPC >= 0 && nFirstNPC < 9)
    {
        m_bForcedNPC = TRUE;
        m_aPartyMembers[nFirstNPC].m_bForced = 1;
    }
    if (nSecondNPC >= 0 && nSecondNPC < 9)
    {
        m_bForcedNPC = TRUE;
        m_aPartyMembers[nSecondNPC].m_bForced = 1;
    }
}

#ifdef _XBOX

inline void SetButtonToggled(CSWGuiButtonToggle& cButton, BOOL bToggled)
{
    cButton.m_bIsSelected = bToggled;
}
// PC 0x006BECC0
inline void CSWGuiPartySelection::SetAddRemoveLabel(BOOL bAdd)
{
    if (bAdd)
        m_aLabels[LABEL_ADD_REMOVE].m_cText.m_cParams.SetStrRef(0x9637);
    else
        m_aLabels[LABEL_ADD_REMOVE].m_cText.m_cParams.SetStrRef(0x9638);
}
#endif

#ifndef _XBOX
inline CSWGuiPartySelectionButton::~CSWGuiPartySelectionButton()  // PC 0x006BE360
{
}

inline CSWGuiPartySelectionButton::CSWGuiPartySelectionButton()
{
    m_bPartySelected = FALSE;
}
// PC 0x006BE370
void CSWGuiPartySelectionButton::SetSelected(BOOL bSelected)
{
    m_bPartySelected = bSelected;
    if (bSelected)
    {
        m_cBorder.m_cParams.m_fHilightAlpha = 1.0f;
        m_cBorder.m_cParams.m_vColor = CGuiInGame::COLOR_GREEN;
        m_cHilite.m_cParams.m_vColor = CGuiInGame::COLOR_GREEN;
        m_cHilite.m_cParams.SetPulsingAlpha(TRUE, TRUE, FALSE);
    }
    else
    {
        m_cBorder.m_cParams.m_fHilightAlpha = 0.0f;
        m_cHilite.m_cParams.m_vColor = CGuiInGame::COLOR_YELLOW;
        m_cHilite.m_cParams.SetPulsingAlpha(TRUE, TRUE, FALSE);
    }
}
// Dead code: not in the PC executable
BOOL CSWGuiPartySelectionButton::GetSelected()
{
    return m_bPartySelected;
}
#endif
// PC 0x006BE420  Xbox 0x000F3FC0
inline CSWGuiPartySelectionData::~CSWGuiPartySelectionData()
{
}
// PC 0x006BE490  Xbox 0x000F2B00
void CSWGuiPartySelection::OnPanelRemoved()
{
    CSWPartyTable* pPartyTable =
        g_pAppManager->GetServerExoApp()->GetPartyTable();
    for (int nNPC = 0; nNPC < 9; nNPC++)
    {
        if (m_aPartyMembers[nNPC].m_bSpawned == 0)
        {
            pPartyTable->KillNPCObject(nNPC, TRUE);
        }
    }
#ifndef _XBOX
    CSWGuiPanel::OnPanelRemoved();
#endif
}
// PC 0x006BFA40  Xbox 0x000F4020
CSWGuiPartySelection::CSWGuiPartySelection(CSWGuiManager* pManager)
    : CSWGuiPanel(pManager)
{
    CExoString sName;
    m_bForcedNPC = FALSE;
    StartLoadFromLayout("partyselection");
    for (int nNPC = 0; nNPC < 9; nNPC++)
    {
        sName.Format("LBL_NA%d", nNPC);
        InitControl(m_aPartyMembers[nNPC].m_lblNotAvailable, sName, TRUE);
        sName.Format("LBL_CHAR%d", nNPC);
        InitControl(m_aPartyMembers[nNPC].m_lblCharacter, sName, TRUE);
        sName.Format("BTN_NPC%d", nNPC);
        InitControl(m_aPartyMembers[nNPC].m_btnNPC, sName, TRUE);
#ifdef _XBOX
        m_aPartyMembers[nNPC].m_btnNPC.m_nToggleEvent = -1;
#endif
        m_aPartyMembers[nNPC].m_btnNPC.AddEvent(GUIEVENT_A_BUTTON, this,
            (CSWGuiEventHandler)&CSWGuiPartySelection::OnToggled);
        m_aPartyMembers[nNPC].m_btnNPC.AddEvent(GUIEVENT_START_BUTTON, this,
            (CSWGuiEventHandler)&CSWGuiPartySelection::OnToggled);
        m_aPartyMembers[nNPC].m_btnNPC.AddEvent(GUIEVENT_MOUSE_ENTER, this,
            (CSWGuiEventHandler)&CSWGuiPartySelection::OnEnter);
        m_aPartyMembers[nNPC].m_btnNPC.AddEvent(GUIEVENT_MOUSE_EXIT, this,
            (CSWGuiEventHandler)&CSWGuiPartySelection::OnExit);
#ifdef _XBOX
        m_aPartyMembers[nNPC].m_btnNPC.m_nIndex = (int)&m_aPartyMembers[nNPC];
#else
        m_aPartyMembers[nNPC].m_btnNPC.SetPartyData(&m_aPartyMembers[nNPC]);
#endif
        m_aPartyMembers[nNPC].m_btnNPC.m_cHilite.m_cParams.m_vColor = CGuiInGame::COLOR_YELLOW;
        m_aPartyMembers[nNPC].m_btnNPC.m_cHilite.m_cParams.SetPulsingAlpha(TRUE, TRUE, FALSE);
#ifdef _XBOX
        m_aPartyMembers[nNPC].m_btnNPC.m_cToggleBorder.m_cParams.m_vColor = CGuiInGame::COLOR_GREEN;
        m_aPartyMembers[nNPC].m_btnNPC.m_cToggleHilite.m_cParams.m_vColor = CGuiInGame::COLOR_GREEN;
        m_aPartyMembers[nNPC].m_btnNPC.m_cToggleHilite.m_cParams.SetPulsingAlpha(TRUE, 1, 0);
#endif
        m_aPartyMembers[nNPC].m_bForced = 0;
        m_aPartyMembers[nNPC].m_nNPC = nNPC;
    }
    InitControl(m_lblCount, "LBL_COUNT", TRUE);
#ifdef _XBOX
    InitControl(m_lblB, "LBL_B", TRUE);
    InitControl(m_lblBack, "LBL_BACK", TRUE);
#endif
    InitControl(m_lblNPCName, "LBL_NPC_NAME", TRUE);
    InitControl(m_lblNPCLevel, "LBL_NPC_LEVEL", TRUE);
    InitControl(m_lbl3D, "LBL_3D", TRUE);
    InitControl(m_aLabels[LABEL_TITLE], "LBL_TITLE", TRUE);
#ifdef _XBOX
    InitControl(m_aLabels[1], "LBL_A", TRUE);
    InitControl(m_aLabels[LABEL_ADD_REMOVE], "LBL_ACCEPT", TRUE);
#endif
    InitControl(m_aLabels[LABEL_AVAILABLE], "LBL_AVAILABLE", TRUE);
    InitControl(m_aLabels[LABEL_BEVEL_L], "LBL_BEVEL_L", TRUE);
    InitControl(m_aLabels[LABEL_BEVEL_R], "LBL_BEVEL_R", TRUE);
    InitControl(m_aLabels[LABEL_BEVEL_M], "LBL_BEVEL_M", TRUE);
    InitControl(m_btnDone, "BTN_DONE", TRUE);
#ifndef _XBOX
    InitControl(m_btnBack, "BTN_BACK", TRUE);
    InitControl(m_btnAccept, "BTN_ACCEPT", TRUE);
#endif
    StopLoadFromLayout();
    m_aLabels[LABEL_BEVEL_R].m_cBorder.m_cParams.m_fRotation = 180.0f;
#ifdef _XBOX
    m_btnDone.m_cBorder.m_cParams.m_vColor = CGuiInGame::COLOR_BLUE;
    m_btnDone.m_cHilite.m_cParams.m_vColor = CGuiInGame::COLOR_YELLOW;
    m_btnDone.m_cHilite.m_cParams.SetPulsingAlpha(TRUE, 1, 0);
#endif
    m_btnDone.AddEvent(GUIEVENT_A_BUTTON, this,
        (CSWGuiEventHandler)&CSWGuiPartySelection::OnDone);
    m_btnDone.AddEvent(GUIEVENT_START_BUTTON, this,
        (CSWGuiEventHandler)&CSWGuiPartySelection::OnDone);
#ifdef _XBOX
    m_btnDone.AddEvent(GUIEVENT_MOUSE_ENTER, this,
        (CSWGuiEventHandler)&CSWGuiPartySelection::OnEnterDone);
#else
    m_btnBack.SetFocusable(FALSE);
    m_btnBack.AddEvent(GUIEVENT_A_BUTTON, this,
        (CSWGuiEventHandler)&CSWGuiPanel::OnBButtonPressed);
    m_btnAccept.SetFocusable(FALSE);
    m_btnAccept.AddEvent(GUIEVENT_A_BUTTON, this,
        (CSWGuiEventHandler)&CSWGuiPartySelection::OnToggled);
    m_pSelectedControl = NULL;
    m_btnDone.SetFocusable(FALSE);
#endif
    m_bPlaySound = FALSE;
}
// PC 0x006BEDE0  Xbox 0x000F3430
void CSWGuiPartySelection::HandleInputEvent(int nEvent, int nState)
{
    if (nState != 0 && (nEvent == GUIEVENT_B_BUTTON || nEvent == GUIEVENT_BACK_BUTTON))
    {
        m_pManager->PlayGuiSound(CSWGuiManager::GUISOUND_CLICKED_DEFAULT);
        if (!m_bPlaySound && !m_bForcedNPC)
        {
#ifdef _XBOX
            for (int nNPC = 0; nNPC < 9; nNPC++)
            {
                SetButtonToggled(m_aPartyMembers[nNPC].m_btnNPC, m_aPartyMembers[nNPC].m_nPartyIndex != -1);
            }
#else
            CSWGuiPartySelectionData* pData = m_aPartyMembers;
            int nCount = 9;
            do
            {
#ifdef _XBOX
                pData->m_btnNPC.m_bIsSelected = pData->m_nPartyIndex != -1;
#else
                pData->m_btnNPC.SetSelected(pData->m_nPartyIndex != -1);
#endif
                pData++;
                nCount--;
            } while (nCount != 0);
#endif
            AcceptParty();
        }
        else
        {
            CSWGuiMessageBox* pMessageBox =
                g_pAppManager->GetClientExoApp()->GetInGameGui()->m_pMessageBox;
            pMessageBox->SetAllowCancel(FALSE);
            pMessageBox->SetCallback(NULL, 0, NULL);
            pMessageBox->SetMessage(STRREF_CANNOT_CANCEL);
            m_pManager->AddPanel(pMessageBox, SWGUI_PANEL_FLAG_PUSH_MODAL, TRUE);
        }
    }
    return CSWGuiPanel::HandleInputEvent(nEvent, nState);
}
// PC 0x006BEEB0  Xbox 0x000F3610
void CSWGuiPartySelection::OnPanelAdded()
{
    CServerExoApp* pServer = g_pAppManager->GetServerExoApp();
    CClientExoApp* pClient = g_pAppManager->GetClientExoApp();
    CSWParty* pParty = pClient->GetSWParty();
    CSWPartyTable* pPartyTable = pServer->GetPartyTable();
#ifdef _XBOX
    if (m_bForcedNPC || m_bPlaySound)
        m_lblBack.m_cText.m_cParams.SetColor(CGuiInGame::DISABLED_TEXT);
    else
        m_lblBack.m_cText.m_cParams.SetColor(CGuiInGame::COLOR_BLUE);
#else
    if (m_bForcedNPC || m_bPlaySound)
    {
        m_btnBack.m_cText.m_cParams.SetColor(CGuiInGame::DISABLED_TEXT);
        m_btnBack.m_cBorder.m_cParams.m_vColor = CGuiInGame::DISABLED_ICON_COLOR;
    }
    else
    {
        m_btnBack.m_cText.m_cParams.SetColor(CGuiInGame::COLOR_BLUE);
        m_btnBack.m_cBorder.m_cParams.m_vColor = CGuiInGame::ENABLED_ICON_COLOR;
    }
#endif
    if (m_bForcedNPC)
        m_nSelectedCount = 0;
    else
        m_nSelectedCount = pPartyTable->m_nNumMembers;
    pParty->SetLeader(CSWParty::LEADER_PLAYER);
    pPartyTable->AddGameInProgress();
    for (int nNPC = 0; nNPC < CSWPartyTable::MAX_NPCS; nNPC++)
    {
        CResRef cPortrait;
#ifdef _XBOX
        SetButtonToggled(m_aPartyMembers[nNPC].m_btnNPC, FALSE);
#else
        m_aPartyMembers[nNPC].m_btnNPC.SetSelected(FALSE);
#endif
        if (pPartyTable->GetIsNPCAvailable(nNPC))
        {
            OBJECT_ID oidNPC = pPartyTable->GetNPCObject(nNPC, FALSE, TRUE);
            CSWSCreature* pCreature = pServer->GetCreatureByGameObjectID(oidNPC);
            if (pCreature != NULL)
            {
                pPartyTable->SaveMember(nNPC, FALSE);
                cPortrait = pCreature->GetPortrait();
                m_aPartyMembers[nNPC].m_bSpawned = 1;
            }
            else
            {
                oidNPC = pPartyTable->GetNPCObject(nNPC, TRUE, TRUE);
                pCreature = pServer->GetCreatureByGameObjectID(oidNPC);
                if (pCreature != NULL)
                    cPortrait = pCreature->GetPortrait();
                m_aPartyMembers[nNPC].m_bSpawned = 0;
            }
            m_aPartyMembers[nNPC].m_bSelectable = 1;
            if (pPartyTable->GetIsMember(nNPC))
            {
                OBJECT_ID oidClient = pClient->ServerToClientObjectId(oidNPC);
                m_aPartyMembers[nNPC].m_nPartyIndex = pParty->GetIndex(oidClient);
            }
            else
                m_aPartyMembers[nNPC].m_nPartyIndex = -1;
            if (m_bForcedNPC)
            {
                if (m_aPartyMembers[nNPC].m_bForced != 0)
                {
#ifdef _XBOX
                    SetButtonToggled(m_aPartyMembers[nNPC].m_btnNPC, TRUE);
#else
                    m_aPartyMembers[nNPC].m_btnNPC.SetSelected(TRUE);
#endif
                    m_nSelectedCount++;
                    m_aPartyMembers[nNPC].m_bSelectable = 0;
                }
            }
            else if (pPartyTable->GetIsMember(nNPC))
#ifdef _XBOX
                SetButtonToggled(m_aPartyMembers[nNPC].m_btnNPC, TRUE);
#else
                m_aPartyMembers[nNPC].m_btnNPC.SetSelected(TRUE);
#endif
            if (pPartyTable->GetNPCSelectability(nNPC))
                m_aPartyMembers[nNPC].m_lblCharacter.m_cBorder.m_cParams.m_fHilightAlpha = 1.0f;
            else
            {
                m_aPartyMembers[nNPC].m_lblCharacter.m_cBorder.m_cParams.m_fHilightAlpha = 0.25f;
                m_aPartyMembers[nNPC].m_bSelectable = 0;
            }
            m_aPartyMembers[nNPC].m_lblCharacter.SetShown(TRUE);
            m_aPartyMembers[nNPC].m_lblCharacter.m_cBorder.m_cParams.SetFillImage(cPortrait, FALSE);
            m_aPartyMembers[nNPC].m_lblNotAvailable.SetShown(FALSE);
        }
        else
        {
            m_aPartyMembers[nNPC].m_bSelectable = 0;
            m_aPartyMembers[nNPC].m_bSpawned = 1;
            m_aPartyMembers[nNPC].m_nPartyIndex = -1;
            m_aPartyMembers[nNPC].m_lblNotAvailable.SetShown(TRUE);
            m_aPartyMembers[nNPC].m_lblCharacter.SetShown(FALSE);
        }
    }
    UpdateCount();
    pPartyTable->RemoveGameInProgress();
#ifdef _XBOX
    SetActiveControl(&m_btnDone, FALSE);
#else
    SetActiveControl(&m_btnAccept, FALSE);
    CSWGuiPanel::OnPanelAdded();
#endif
    g_pAppManager->GetClientExoApp()->ShowTutorialWindow(
        CClientExoApp::TUTORIAL_PARTY_SELECTION, OBJECT_INVALID, OBJECT_INVALID, 0);
}
// PC 0x006BE4E0  Xbox 0x000F2B90
void CSWGuiPartySelection::UpdateCount()
{
    CExoString sCount;
    sCount.Format("%d", 2 - m_nSelectedCount);
    m_lblCount.m_cText.m_cParams.SetText(sCount);
}
// PC 0x006BE560  Xbox 0x000F2C10
void CSWGuiPartySelection::AcceptParty()
{

    Vector vPosition;
    int nFormationMember = 1;
    CServerExoApp* pServer = g_pAppManager->GetServerExoApp();
    CClientExoApp* pClient = g_pAppManager->GetClientExoApp();
    CSWSCreature* pPlayer =
        pServer->GetCreatureByGameObjectID(pServer->GetPlayerCreatureId());
    CSWParty* pParty = pClient->GetSWParty();
    CSWPartyTable* pPartyTable = pServer->GetPartyTable();
    CSWCCreature* pClientCreature;

    for (int nNPC = 0; nNPC < CSWPartyTable::MAX_NPCS; nNPC++)
    {
        if (m_aPartyMembers[nNPC].m_nPartyIndex != -1 &&
#ifdef _XBOX
            m_aPartyMembers[nNPC].m_btnNPC.m_bIsSelected == 0)
#else
            m_aPartyMembers[nNPC].m_btnNPC.m_bPartySelected == FALSE)
#endif
        {
            pClientCreature =
                pParty->GetCharacter(m_aPartyMembers[nNPC].m_nPartyIndex);
            if (pClientCreature != NULL)
            {
                for (int nMember = 0; nMember < CSWPartyTable::MAX_NPCS; nMember++)
                {
                    if (m_aPartyMembers[nMember].m_nPartyIndex != -1 &&
                        m_aPartyMembers[nMember].m_nPartyIndex >
                            m_aPartyMembers[nNPC].m_nPartyIndex)
                        m_aPartyMembers[nMember].m_nPartyIndex--;
                }
                pClientCreature->SetInParty(FALSE);
                CSWSCreature* pCreature = pClientCreature->GetServerCreature();
                if (pCreature != NULL)
                {
                    pCreature->SetInParty(FALSE, TRUE);
                    pPartyTable->RemoveMember(nNPC);
                    m_aPartyMembers[nNPC].m_bSpawned = 0;
                }
            }
        }
    }

    Vector vOrientation = pPlayer->m_vOrientation;
    pParty->RecaulateFollowPoint();
    for (int nNPC = 0; nNPC < CSWPartyTable::MAX_NPCS; nNPC++)
    {
        if (m_aPartyMembers[nNPC].m_nPartyIndex == -1 &&
#ifdef _XBOX
            m_aPartyMembers[nNPC].m_btnNPC.m_bIsSelected != 0)
#else
            m_aPartyMembers[nNPC].m_btnNPC.m_bPartySelected != FALSE)
#endif
        {
            int nPartyMember = pParty->m_nCharacters;
            EXOXBOXASSERT(nPartyMember >= 0 && nPartyMember < 3);
            Vector vOffset = pParty->m_aPartyMemberData[nPartyMember].m_vFormationOffset;
            EXOXBOXASSERT(nPartyMember >= 0 && nPartyMember < 3);
            Vector vFollowPosition = pParty->m_aPartyMemberData[nPartyMember].m_vFormationPosition;
            if (!vFollowPosition.IsZero())
            {
                EXOXBOXASSERT(nPartyMember >= 0 && nPartyMember < 3);
                int nPathIndex = pParty->m_aPartyMemberData[nPartyMember].m_nFormationPathIndex;
                float fFacing = pParty->m_cFollowPaths.GetPathData(nPathIndex)->m_fFacing;
                vPosition = vFollowPosition +
                    Quaternion(Vector(0.0f, 0.0f, 1.0f), DegToRad(fFacing)) * vOffset;
            }
            else
            {
                vPosition = pParty->GetWorldFormationPosition(
                    pPlayer->m_vPosition, vOrientation, nFormationMember);
            }
            Vector vSpawnOrientation;
            Vector vSpawnPosition;
            OBJECT_ID oidCreature = pPartyTable->SpawnNPC(
                nNPC, TRUE, vSpawnPosition, vSpawnOrientation, TRUE);
            pServer->ComputeSafeLocation(vPosition, 5.0f, oidCreature, TRUE, &vPosition);
            CSWSCreature* pCreature = pServer->GetCreatureByGameObjectID(oidCreature);
            pClientCreature = pCreature->GetClientCreature();
            Vector vLeaderPosition = pParty->GetCharacter(0)->m_vPosition;
            CPathfindInformation* pPathfind = pCreature->GetPathfindInformation();
            float fDistance = pPathfind->m_fPersonalSpace;
            float fWidth = pPathfind->m_fHeight;
            int nLineResult = pServer->GetModule()->GetArea()->TestDirectLine(
                vPosition, vLeaderPosition, fDistance, fWidth, 1, NULL);
            if (nLineResult != CSWSArea::DIRECT_LINE_CLEAR &&
                nLineResult != CSWSArea::DIRECT_LINE_BLOCKED_CREATURE)
            {
                EXOXBOXASSERT(nPartyMember >= 0 && nPartyMember < 3);
                int nPathIndex = pParty->m_aPartyMemberData[nPartyMember].m_nFormationPathIndex;
                vPosition = pParty->m_cFollowPaths.GetPathData(nPathIndex)->m_vPosition;
                pServer->ComputeSafeLocation(vPosition, 5.0f, oidCreature, TRUE, &vPosition);
            }
            pCreature->SetPosition(vPosition, TRUE, TRUE, FALSE);
            pCreature->SetOrientation(vOrientation);
            pPartyTable->AddMember(nNPC, oidCreature);
            pCreature->ClearAllActions(TRUE);
            pCreature->GetPathfindInformation()->ResetWayPointData();
            pCreature->SetInParty(TRUE, TRUE);
            pCreature->AIUpdate();
            if (pPlayer->GetVisibleListElement(pCreature->GetId()) == NULL)
                pPlayer->AddToVisibleList(pCreature->GetId(), TRUE, TRUE);
            if (pClientCreature != NULL)
                pClientCreature->SetInParty(TRUE);
            nFormationMember++;
            m_aPartyMembers[nNPC].m_bSpawned = 1;
        }
    }
    for (int nNPC = 0; nNPC < CSWPartyTable::MAX_NPCS; nNPC++)
        m_aPartyMembers[nNPC].m_bForced = 0;
    pServer->m_pcExoAppInternal->UpdateClientGameObjects(TRUE);
    m_bForcedNPC = FALSE;
    pClient->SetRunScript(m_sRunScript);
    if (g_bCreateAllGUIs)
    {
        SetModal(FALSE);
    }
    else
    {
        g_pAppManager->GetClientExoApp()->GetInGameGui()->m_pPartySelectionPanel = NULL;
        m_bDeferredRemoval = 0;
        m_nExitState = EXITSTATE_DELETE;
    }
    GetManager()->PopModalPanel();
    if (m_sRunScript != "")
    {
        g_pAppManager->GetClientExoApp()->GetInGameGui()->m_bTransitionScriptRunning = TRUE;
        g_pVirtualMachine->RunScript(&m_sRunScript, 0, FALSE);
        m_sRunScript = "";
        g_pAppManager->GetClientExoApp()->GetInGameGui()->m_bTransitionScriptRunning = FALSE;
    }
    if (m_nInputClass == INPUT_CLASS_GAME && g_pAppManager->GetClientExoApp()->GetPausedByCombat())
        g_pAppManager->GetClientExoApp()->SetPausedByCombat(FALSE, 0, FALSE);
    if (m_bPlaySound)
    {
        GetManager()->PlayGuiSound(CSWGuiManager::GUISOUND_FULLSCREEN_PANEL_REMOVED);
        g_pExoSound->SetSoundMode(CExoSound::CEXOSOUND_MODE_GENERIC);
    }
    g_pAppManager->GetClientExoApp()->SetInputClass(m_nInputClass, TRUE);
    CGuiInGame* pInGame = g_pAppManager->GetClientExoApp()->GetInGameGui();
    pInGame->m_pMessageBox->m_nPreviousInputClass = m_nInputClass;
}
// PC 0x006BF2A0  Xbox 0x000F38D0
void CSWGuiPartySelection::OnToggled(CSWGuiControl* pControl)
{
    CSWGuiPartySelectionButton* pButton = (CSWGuiPartySelectionButton*)pControl;
    BOOL bEnabled = pControl->m_bSelected;
    if (bEnabled)
    {
        if (pControl->GetEvent() == 45)
        {
            m_pManager->PlayGuiSound(pControl->GetGuiSound());
        }
        CSWGuiPartySelectionData* pData;
#ifdef _XBOX
        pData = (CSWGuiPartySelectionData*)pControl->GetUserData();
#else
        if (pControl == &m_btnAccept)
        {
            pData = (CSWGuiPartySelectionData*)m_pSelectedControl;
            if (pData == NULL)
            {
                return;
            }
            pButton = &pData->m_btnNPC;
        }
        else
        {
            pData = (CSWGuiPartySelectionData*)pControl->GetUserData();
        }
#endif
        if (pData->m_bSelectable != 0)
        {
#ifdef _XBOX
            if (pButton->m_bIsSelected != 0)
#else
            if (pButton->m_bPartySelected)
#endif
            {
                m_nSelectedCount--;
#ifdef _XBOX
                pButton->m_bIsSelected = 0;
#else
                pButton->SetSelected(FALSE);
#endif
            }
            else if (m_nSelectedCount < 2)
            {
                m_nSelectedCount++;
#ifdef _XBOX
                pButton->m_bIsSelected = 1;
#else
                pButton->SetSelected(TRUE);
#endif
            }
#ifdef _XBOX
            SetAddRemoveLabel(pButton->m_bIsSelected == 0);
#else
            SetAddRemoveLabel(pButton->m_bPartySelected == FALSE);
#endif
            UpdateCount();
        }
        else
        {
            CSWGuiMessageBox* pMessageBox =
                g_pAppManager->GetClientExoApp()->GetInGameGui()->m_pMessageBox;
            pMessageBox->SetAllowCancel(FALSE);
            pMessageBox->SetCallback(NULL, 0, NULL);
            if (pData->m_bForced != 0)
            {
                pMessageBox->SetMessage(STRREF_MUST_BE_MEMBER);
            }
            else
            {
                pMessageBox->SetMessage(STRREF_UNABLE_TO_JOIN);
            }
            m_pManager->AddPanel(pMessageBox, SWGUI_PANEL_FLAG_PUSH_MODAL, TRUE);
        }
    }
}
// PC 0x006BF3B0  Xbox 0x000F39F0
void CSWGuiPartySelection::OnDone(CSWGuiControl* pControl)
{
    if (pControl->m_bSelected)
    {
        if (pControl->GetEvent() == 45)
        {
            m_pManager->PlayGuiSound(CSWGuiManager::GUISOUND_CLICKED_DEFAULT);
        }
        if (m_bPlaySound)
        {
            unsigned char nSelected = 0;
            unsigned char nForced = 0;
            unsigned char nSelectable = 0;
            for (int i = 0; i < 9; i++)
            {
                if (m_aPartyMembers[i].m_bSelectable != 0)
                    nSelectable++;
                if (m_aPartyMembers[i].m_bForced != 0)
                    nForced++;
#ifdef _XBOX
                if (m_aPartyMembers[i].m_btnNPC.m_bIsSelected != 0)
#else
                if (m_aPartyMembers[i].m_btnNPC.m_bPartySelected)
#endif
                    nSelected++;
            }
            if (nSelectable == 0 || nForced == 2)
            {
                AcceptParty();
#ifndef _XBOX
                g_pAppManager->GetClientExoApp()->GetInGameGui()
                    ->m_pPartySelection = 0;
#endif
            }
            else if (nSelectable > 0)
            {
                CSWGuiMessageBox* pMessageBox =
                    g_pAppManager->GetClientExoApp()->GetInGameGui()
                        ->m_pMessageBox;
                pMessageBox->SetAllowCancel(TRUE);
                if (nSelectable <= 1 || nSelected >= 2)
                    pMessageBox->SetMessage(STRREF_CONFIRM_PARTY);
                else
                    pMessageBox->SetMessage(STRREF_CONFIRM_SMALL_PARTY);
                pMessageBox->SetCallback(
                    this,
                    (CSWGuiEventHandler)&CSWGuiPartySelection::
                        ConfirmPartySelection,
                    NULL);
                m_pManager->AddPanel(pMessageBox, SWGUI_PANEL_FLAG_PUSH_MODAL, TRUE);
            }
        }
        else
        {
            AcceptParty();
        }
    }
}
// PC 0x006BEC90  Xbox 0x000F33A0
void CSWGuiPartySelection::ConfirmPartySelection(CSWGuiControl*)
{
    CGuiInGame* pInGame = g_pAppManager->GetClientExoApp()->GetInGameGui();
    if (pInGame->m_pMessageBox->m_bAccepted != 0)
    {
        AcceptParty();
    }
}
// PC 0x006BF5B0  Xbox 0x000F3B30
void CSWGuiPartySelection::OnEnter(CSWGuiControl* pControl)
{
    CServerExoApp* pServer = g_pAppManager->GetServerExoApp();
    CSWPartyTable* pPartyTable = pServer->GetPartyTable();
    CSWGuiPartySelectionData* pData =
        (CSWGuiPartySelectionData*)pControl->GetUserData();
    if (pPartyTable->GetIsNPCAvailable(pData->m_nNPC))
    {
        CSWSCreature* pCreature = pServer->GetCreatureByGameObjectID(
            pPartyTable->GetNPCObject(pData->m_nNPC, FALSE, TRUE));
        if (pCreature != NULL)
        {
            CExoString sPortrait;
            pCreature->GetPortrait().CopyToString(sPortrait);
            sPortrait = sPortrait + "3";
            if (pCreature->GetStats()->m_nAlignmentGoodEvil <
                CSWSCreatureStats::DARK_PORTRAIT_ALIGNMENT_THRESHOLD)
            {
                CExoString sEvilPortrait = sPortrait + "e";
                if (g_pExoResMan->Exists(sEvilPortrait, RESTYPE_TGA) ||
#ifdef _XBOX
                    g_pExoResMan->Exists(sEvilPortrait, RESTYPE_TXB,
#else
                    g_pExoResMan->Exists(sEvilPortrait, RESTYPE_TPC,
#endif
                                       (unsigned long*)0))
                    sPortrait = sEvilPortrait;
            }
            m_lbl3D.m_cBorder.m_cParams.SetFillImage(sPortrait, FALSE);
            CExoString sLevel;
            sLevel.Format("%s %d %s",
                g_pTlkTable->GetSimpleString(STRREF_LEVEL).CStr(),
                pCreature->GetStats()->GetLevel(),
                pCreature->GetStats()->GetClassString(
                    pCreature->GetStats()->GetNumClasses() - 1).CStr());
            m_lblNPCName.m_cText.m_cParams.SetText(
                pCreature->GetStats()->GetFullName());
            m_lblNPCLevel.m_cText.m_cParams.SetText(sLevel);
            m_lbl3D.SetShown(TRUE);
            m_lblNPCName.SetShown(TRUE);
            m_lblNPCLevel.SetShown(TRUE);
            if (m_nSelectedCount < MAX_SELECTED_NPCS && pData->m_bSelectable != 0)
                m_aLabels[LABEL_ADD_REMOVE].m_cText.m_cParams.SetColor(
                    CGuiInGame::COLOR_BLUE);
            else
                m_aLabels[LABEL_ADD_REMOVE].m_cText.m_cParams.SetColor(
                    CGuiInGame::DISABLED_TEXT);
#ifdef _XBOX
            SetAddRemoveLabel(((CSWGuiPartySelectionButton*)pControl)->m_bIsSelected == 0);
#else
            BOOL bSelected = ((CSWGuiPartySelectionButton*)pControl)->m_bPartySelected;
            SetAddRemoveLabel(bSelected == FALSE);
#endif
        }
        else
        {
            m_lblNPCName.m_cText.m_cParams.SetText("I am broken");
            m_lblNPCLevel.m_cText.m_cParams.SetText("So very very broken");
            m_lblNPCName.SetShown(TRUE);
            m_lblNPCLevel.SetShown(TRUE);
            m_lbl3D.SetShown(FALSE);
            m_aLabels[LABEL_ADD_REMOVE].m_cText.m_cParams.SetColor(
                CGuiInGame::DISABLED_TEXT);
            SetAddRemoveLabel(TRUE);
        }
#ifndef _XBOX
        if (m_pSelectedControl != NULL)
            m_pSelectedControl->SetActive(FALSE);
        m_pSelectedControl = &pData->m_btnNPC;
        m_pSelectedControl->SetActive(TRUE);
#endif
    }
    else
    {
        m_lbl3D.SetShown(FALSE);
        m_lblNPCName.SetShown(FALSE);
        m_lblNPCLevel.SetShown(FALSE);
        m_aLabels[LABEL_ADD_REMOVE].m_cText.m_cParams.SetColor(
            CGuiInGame::DISABLED_TEXT);
        SetAddRemoveLabel(TRUE);
#ifndef _XBOX
        if (m_pSelectedControl != NULL)
        {
            m_pSelectedControl->SetActive(FALSE);
            m_pSelectedControl = NULL;
        }
#endif
    }
}

#ifndef _XBOX
void CSWGuiPartySelection::SetAddRemoveLabel(BOOL bAdd)  // PC 0x006BECC0
{
    CSWGuiTextParams* pButtonLabel;
    if (bAdd)
    {
        m_aLabels[2].m_cText.m_cParams.SetStrRef(0x9637);
        pButtonLabel = &m_btnAccept.m_cText.m_cParams;
        pButtonLabel->SetStrRef(0x9637);
        if (m_nSelectedCount >= 2)
        {
            pButtonLabel->SetColor(CGuiInGame::DISABLED_TEXT);
            m_btnAccept.m_cBorder.m_cParams.m_vColor =
                CGuiInGame::DISABLED_ICON_COLOR;
            return;
        }
    }
    else
    {
        m_aLabels[2].m_cText.m_cParams.SetStrRef(0x9638);
        pButtonLabel = &m_btnAccept.m_cText.m_cParams;
        pButtonLabel->SetStrRef(0x9638);
    }
    pButtonLabel->SetColor(CGuiInGame::COLOR_BLUE);
    m_btnAccept.m_cBorder.m_cParams.m_vColor = CGuiInGame::ENABLED_ICON_COLOR;
}
#endif

// Dead code: not in the PC executable
void CSWGuiPartySelection::OnEnterDone(CSWGuiControl* pControl)  // Xbox 0x000F2B40
{
    m_lbl3D.SetShown(FALSE);
    m_lblNPCName.SetShown(FALSE);
    m_lblNPCLevel.SetShown(FALSE);
    m_aLabels[2].m_cText.m_cParams.SetColor(CGuiInGame::COLOR_BLUE);
    m_aLabels[2].m_cText.m_cParams.SetStrRef(STRREF_ACCEPT);
}

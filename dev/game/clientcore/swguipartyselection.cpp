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
#include "nwmessage.h"
#include "nwccreature.h"
#include "nwccreaturestats.h"
#include "nwccreatureappearance.h"
#include "swmain.h"
#include "aurcamera.h"
#include "aurscene.h"
#include "math3d.h"

#ifdef _XBOX

inline void SetButtonToggled(CSWGuiButtonToggle& cButton, BOOL bToggled)
{
    cButton.m_bIsSelected = bToggled;
}

inline void CSWGuiPartySelection::SetAddRemoveLabel(BOOL bAdd)
{
    if (bAdd)
        m_aLabels[LABEL_ADD_REMOVE].m_cText.m_cParams.SetStrRef(STRREF_ADD);
    else
        m_aLabels[LABEL_ADD_REMOVE].m_cText.m_cParams.SetStrRef(STRREF_REMOVE);
}
#endif

#ifndef _XBOX
inline CSWGuiPartySelectionButton::~CSWGuiPartySelectionButton()
{
}

// PC 0x0071DEB0 GOG 0x0071DBF0
void CSWGuiPartySelectionButton::SetSelected(BOOL bSelected)
{
    m_bPartySelected = bSelected;
    m_cBorder.m_cParams.m_fHilightAlpha = 1.0f;
    if (bSelected)
    {
        m_cBorder.m_cParams.m_vColor = CGuiInGame::DISABLED_TEXT;
        m_cHilite.m_cParams.m_vColor = CGuiInGame::COLOR_NEW_HIGHLIGHT;
        m_cHilite.m_cParams.SetPulsingAlpha(TRUE, 1, 0);
    }
    else
    {
        m_cBorder.m_cParams.m_vColor = CGuiInGame::COLOR_NEW_GREEN;
        m_cHilite.m_cParams.m_vColor = CGuiInGame::COLOR_NEW_TEXT;
        m_cHilite.m_cParams.SetPulsingAlpha(TRUE, 1, 0);
    }
}

// Dead code: not in the PC executable
int CSWGuiPartySelectionButton::GetSelected()
{
    return m_bPartySelected;
}
#endif

// PC 0x0071EE10 GOG 0x0071EB70 Xbox 0x000F1920
void CSWGuiPartySelection::OnToggled(CSWGuiControl* pControl)
{
    int bEnabled = pControl->m_bSelected;
    if (bEnabled != FALSE)
    {
        CSWGuiMessageBox* pMessageBox;
        if (!m_bCanChangeParty)
        {
            CClientExoApp* pClientExoApp = g_pAppManager->GetClientExoApp();
            CGuiInGame* pInGameGui = pClientExoApp->GetInGameGui();
            pMessageBox = pInGameGui->m_pMessageBox;
            pMessageBox->SetAllowCancel(FALSE);
            pMessageBox->SetCallback(NULL, 0, NULL);
            pMessageBox->SetMessage(m_nCannotChangeStrRef);
            m_pManager->AddPanel(pMessageBox, CSWGuiManager::PANEL_MODE_BACKGROUND, TRUE);
            return;
        }
        if (pControl->GetEvent() == 45)
        {
            m_pManager->PlayGuiSound(pControl->GetGuiSound());
        }
        CSWGuiPartySelectionButton* pButton;
        CSWGuiPartySelectionData* pData;
#ifdef _XBOX
        pButton = (CSWGuiPartySelectionButton*)pControl;
        pData = (CSWGuiPartySelectionData*)pControl->GetUserData();
#else
        if (pControl == &m_btnAccept)
        {
            pData = m_pSelectedData;
            if (pData == NULL)
            {
                return;
            }
            pButton = &pData->m_btnNPC;
        }
        else
        {
            pButton = (CSWGuiPartySelectionButton*)pControl;
            pData = (CSWGuiPartySelectionData*)pControl->GetUserData();
        }
#endif
        if (pData->m_bSelectable != 0)
        {
#ifdef _XBOX
            if (pButton->m_bIsSelected != 0)
#else
            if (pButton->m_bPartySelected != FALSE)
#endif
            {
                m_nSelectedCount--;
#ifdef _XBOX
                pButton->m_bIsSelected = 0;
#else
                pButton->SetSelected(0);
#endif
            }
            else if (m_nSelectedCount < MAX_SELECTED_NPCS)
            {
                m_nSelectedCount++;
#ifdef _XBOX
                pButton->m_bIsSelected = 1;
#else
                pButton->SetSelected(1);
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
            CClientExoApp* pClientExoApp = g_pAppManager->GetClientExoApp();
            CGuiInGame* pInGameGui = pClientExoApp->GetInGameGui();
            pMessageBox = pInGameGui->m_pMessageBox;
            pMessageBox->SetAllowCancel(FALSE);
            pMessageBox->SetCallback(NULL, 0, NULL);
            if (pData->m_bForced != 0)
            {
                pMessageBox->SetMessage(STRREF_MUST_BE_MEMBER);
            }
#ifdef _XBOX
            else if (pButton->m_bIsSelected != 0)
#else
            else if (pButton->m_bPartySelected != FALSE)
#endif
            {
                pMessageBox->SetMessage(STRREF_UNABLE_TO_LEAVE);
            }
            else
            {
                pMessageBox->SetMessage(STRREF_UNABLE_TO_JOIN);
            }
            m_pManager->AddPanel(pMessageBox, CSWGuiManager::PANEL_MODE_BACKGROUND, TRUE);
        }
    }
}
// PC 0x0071EF70 GOG 0x0071ECD0 Xbox 0x000F1AA0
void CSWGuiPartySelection::OnDone(CSWGuiControl* pControl)
{
    if (pControl != NULL)
    {
        if (pControl->m_bSelected == 0)
            return;
        if (pControl->GetEvent() == 45)
        {
            m_pManager->PlayGuiSound(CSWGuiManager::GUISOUND_CLICK);
        }
    }
    if (m_bPlaySound)
    {
        unsigned char nSelected = 0;
        unsigned char nForced = 0;
        unsigned char nSelectable = 0;
        for (int i = 0; i < 12; i++)
        {
            if (m_aPartyMembers[i].m_bSelectable != 0)
                nSelectable++;
            if (m_aPartyMembers[i].m_bForced != 0)
                nForced++;
#ifdef _XBOX
            if (m_aPartyMembers[i].m_btnNPC.m_bIsSelected != 0)
#else
            if (m_aPartyMembers[i].m_btnNPC.m_bPartySelected != FALSE)
#endif
                nSelected++;
        }
        if (nSelectable == 0 || nForced == 2)
        {
            AcceptParty(FALSE);
            g_pAppManager->GetClientExoApp()->SetInputClass(INPUT_CLASS_GAME, TRUE);
#ifndef _XBOX
            g_pAppManager->GetClientExoApp()->GetInGameGui()->m_pPartySelection = 0;
            SetToBeRemoved(TRUE);
#endif
        }
        else if (nSelectable > 0)
        {
            CSWGuiMessageBox* pMessageBox =
                g_pAppManager->GetClientExoApp()->GetInGameGui()->m_pMessageBox;
            pMessageBox->SetAllowCancel(TRUE);
            if (nSelectable <= 1 || nSelected >= 2)
                pMessageBox->SetMessage(STRREF_CONFIRM_PARTY);
            else
                pMessageBox->SetMessage(STRREF_CONFIRM_SMALL_PARTY);
            pMessageBox->SetCallback(
                this,
                (CSWGuiEventHandler)&CSWGuiPartySelection::ConfirmPartySelection,
                NULL);
            m_pManager->AddPanel(pMessageBox, CSWGuiManager::PANEL_MODE_BACKGROUND, TRUE);
        }
    }
    else
    {
        if (!m_bCanChangeParty)
        {
            for (int nNPC = 0; nNPC < 12; nNPC++)
#ifdef _XBOX
                SetButtonToggled(m_aPartyMembers[nNPC].m_btnNPC, m_aPartyMembers[nNPC].m_nPartyIndex != -1);
#else
                m_aPartyMembers[nNPC].m_btnNPC.SetSelected(m_aPartyMembers[nNPC].m_nPartyIndex != -1);
#endif
        }
        AcceptParty(TRUE);
    }
}
// PC 0x0071F1C0 GOG 0x0071EF20 Xbox 0x000F1D50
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
        if (pData->m_pCreature == NULL)
            pData->m_pCreature = new CSWCCreature();
        if (pCreature != NULL)
        {
            CSWSCreatureStats* pStats = pCreature->GetStats();
            CSWCCreatureStats* pPreviewStats = pData->m_pCreature->GetStats();
            pPreviewStats->SetGender(pStats->m_nGender);
            pPreviewStats->SetGoodEvilAlignment(pCreature->GetStats()->m_nGoodEvilAlignment);
            pPreviewStats->SetBaseCNPCAlignment(pCreature->GetStats()->m_nBaseCNPCAlignment);
            for (int nClass = 0; nClass < pStats->GetNumClasses(); nClass++)
                pPreviewStats->SetClass(nClass, pStats->GetClass(nClass));
            if (g_bDo3DGUIs)
            {
                CCAppearanceInfo aAppearance = *pData->m_pCreature->GetAppearance();
                aAppearance.m_nGender = pCreature->m_cAppearanceInfo.m_nAppearancePart1;
                aAppearance.m_nAppearance = pCreature->m_cAppearanceInfo.m_nAppearance;
                if (aAppearance.m_nAppearance == CCAppearanceInfo::APPEARANCE_HANDMAIDEN_DEFAULT)
                    aAppearance.m_nAppearance = CCAppearanceInfo::APPEARANCE_HANDMAIDEN_ROBED_LIGHT;
                aAppearance.m_bUseBodyVariation = TRUE;
                aAppearance.m_nBodyVariation = CCAppearanceInfo::BODY_VARIATION_B;
                aAppearance.m_nTextureVar = 1;
                pData->m_pCreature->SetPortraitId(pCreature->GetPortraitId());
                pData->m_pCreature->SetAppearance(&aAppearance,
                    CSWCCreature::APPEARANCE_PART_BODY | CSWCCreature::APPEARANCE_PART_HEAD, TRUE);
                CAurScene* pScene = m_lbl3D.m_cScene.m_pScene;
                pData->m_pCreature->AttachToScene(pScene);
                pData->m_pCreature->Setup3DScene(m_lbl3D, NULL, pCreature, TRUE);
            }
            CExoString sLevel;
            sLevel.Format("%s %d %s",
                g_pTlkTable->GetSimpleString(STRREF_LEVEL).CStr(),
                pCreature->GetStats()->GetLevel(FALSE),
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
#ifdef _XBOX
                    CGuiInGame::COLOR_NEW_HIGHLIGHT);
#else
                    CGuiInGame::COLOR_BLUE);
#endif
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
        if (m_pSelectedData != NULL && m_pSelectedData != pData)
        {
            if (m_pSelectedData->m_pCreature != NULL)
                m_pSelectedData->m_pCreature->AttachToScene(NULL);
            m_pSelectedData->m_btnNPC.SetActive(FALSE);
        }
        m_pSelectedData = pData;
        pData->m_btnNPC.SetActive(TRUE);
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
        if (m_pSelectedData != NULL)
        {
            if (m_pSelectedData->m_pCreature != NULL)
                m_pSelectedData->m_pCreature->AttachToScene(NULL);
            m_pSelectedData->m_btnNPC.SetActive(FALSE);
            m_pSelectedData = NULL;
        }
#endif
    }
}
// PC 0x0071DF70 GOG 0x0071DD20 Xbox 0x000F0770
void CSWGuiPartySelection::OnPanelRemoved()
{
    CSWPartyTable* pPartyTable =
        g_pAppManager->GetServerExoApp()->GetPartyTable();
    g_pAppManager->GetClientExoApp()->GetSWParty();
    for (int nNPC = 0; nNPC < 12; nNPC++)
    {
        if (m_aPartyMembers[nNPC].m_bSpawned == 0)
        {
            pPartyTable->KillNPCObject(nNPC, TRUE);
        }
        if (m_aPartyMembers[nNPC].m_pCreature != NULL)
        {
            delete m_aPartyMembers[nNPC].m_pCreature;
            m_aPartyMembers[nNPC].m_pCreature = NULL;
        }
    }
#ifndef _XBOX
    g_pAppManager->GetClientExoApp()->GetInGameGui()->EnableCharacterChangeButtons(TRUE);
#endif
    m_bPlaySound = FALSE;
    m_bAllowCancel = FALSE;
#ifndef _XBOX
    CSWGuiPanel::OnPanelRemoved();
#endif
}
#ifdef _XBOX
// Xbox 0x000F07E0
void CSWGuiPartySelection::OnExit(CSWGuiControl* pControl)
{
    CSWGuiPartySelectionData* pData =
        (CSWGuiPartySelectionData*)pControl->m_nIndex;
    if (pData->m_pCreature != NULL)
    {
        delete pData->m_pCreature;
        pData->m_pCreature = NULL;
    }
}
#else
// PC 0x0071E000 GOG 0x0071DDB0
void CSWGuiPartySelection::OnExit(CSWGuiControl* pControl)
{
    CSWGuiPartySelectionData* pData =
        (CSWGuiPartySelectionData*)pControl->GetUserData();
    if (pData->m_pCreature != NULL)
    {
        delete pData->m_pCreature;
        pData->m_pCreature = NULL;
    }
}
#endif
// PC 0x0071E020 GOG 0x0071DDD0 Xbox 0x000F0800
void CSWGuiPartySelection::UpdateCount()
{
    CExoString sCount;
    sCount.Format("%d", MAX_SELECTED_NPCS - m_nSelectedCount);
#ifndef _XBOX
    sCount = sCount + " " + g_pTlkTable->GetSimpleString(STRREF_AVAILABLE_SLOTS);
#endif
    m_lblCount.m_cText.m_cParams.SetText(sCount);
}
// PC 0x0071E140 GOG 0x0071DBA0 Xbox 0x000F0700
void CSWGuiPartySelection::SetForcedNPC(int nFirstNPC, int nSecondNPC)
{
    if (nFirstNPC >= 0 && nFirstNPC < 12)
    {
        m_bForcedNPC = TRUE;
        m_aPartyMembers[nFirstNPC].m_bForced = 1;
    }
    if (nSecondNPC >= 0 && nSecondNPC < 12)
    {
        m_bForcedNPC = TRUE;
        m_aPartyMembers[nSecondNPC].m_bForced = 1;
    }
}
// PC 0x0071E190 GOG 0x0071DEF0 Xbox 0x000F0850
void CSWGuiPartySelection::AcceptParty(BOOL bCancelled)
{
#ifdef _XBOX
    m_bPartyAccepted = TRUE;
#endif
    Vector vPosition;
    int nFormationMember = 1;
    CServerExoApp* pServer = g_pAppManager->GetServerExoApp();
    CClientExoApp* pClient = g_pAppManager->GetClientExoApp();
    CSWSCreature* pPlayer =
        pServer->GetCreatureByGameObjectID(pServer->GetPlayerCreatureId());
    CSWParty* pParty = pClient->GetSWParty();
    CSWPartyTable* pPartyTable = pServer->GetPartyTable();
    CSWCCreature* pClientCreature;
    BOOL bFirstRemoval = TRUE;
    int nMember;

    for (int nNPC = 0; nNPC < CSWPartyTable::MAX_NPCS; nNPC++)
    {
        if (m_aPartyMembers[nNPC].m_nPartyIndex != -1 &&
#ifdef _XBOX
            m_aPartyMembers[nNPC].m_btnNPC.m_bIsSelected == 0)
#else
            m_aPartyMembers[nNPC].m_btnNPC.m_bPartySelected == FALSE)
#endif
        {
            if (bFirstRemoval)
            {
                pParty->SetLeader(-3);
                CSWPartyTable* pTable = g_pAppManager->GetServerExoApp()->GetPartyTable();
                for (nMember = 0; nMember < CSWPartyTable::MAX_NPCS; nMember++)
                {
                    if (pTable->GetIsMember(nMember))
                        m_aPartyMembers[nMember].m_nPartyIndex = pParty->GetIndex(
                            g_pAppManager->m_pClientExoApp->ServerToClientObjectId(pTable->GetNPCObject(nMember, FALSE, FALSE)));
                }
                bFirstRemoval = FALSE;
            }
            pClientCreature =
                pParty->GetCharacter(m_aPartyMembers[nNPC].m_nPartyIndex);
            if (pClientCreature != NULL)
            {
                for (nMember = 0; nMember < CSWPartyTable::MAX_NPCS; nMember++)
                {
                    int nPartyIndex = m_aPartyMembers[nMember].m_nPartyIndex;
                    if (nPartyIndex != -1 &&
                        nPartyIndex > m_aPartyMembers[nNPC].m_nPartyIndex)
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
            pServer->ComputeSafeLocation(vPosition, 5.0f, oidCreature, 1, &vPosition);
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
                pServer->ComputeSafeLocation(vPosition, 5.0f, oidCreature, 1, &vPosition);
            }
            pCreature->SetPosition(vPosition, TRUE, TRUE, FALSE);
            pCreature->SetOrientation(vOrientation);
            pPartyTable->AddMember(nNPC, oidCreature);
            pCreature->ClearAllActions(TRUE);
            pCreature->GetPathfindInformation()->ResetWayPointData();
            pCreature->SetInParty(TRUE, TRUE);
            pCreature->AIUpdate();
            if (pPlayer->GetVisibleListElement(pCreature->GetId()) == NULL)
                pPlayer->AddToVisibleList(pCreature->GetId(), TRUE, TRUE, 0, FALSE);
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
#ifdef _XBOX
    if (!m_bSwitchingPanel &&
        g_pAppManager->GetClientExoApp()->GetInGameGui()->HideSWInGameGui())
#else
    if (g_pAppManager->GetClientExoApp()->GetInGameGui()->HideSWInGameGui(FALSE))
#endif
        g_pAppManager->GetClientExoApp()->SetInputClass(INPUT_CLASS_GAME, TRUE);
    if (m_sRunScript != "")
    {
        g_pAppManager->GetClientExoApp()->GetInGameGui()->m_bTransitionScriptRunning = TRUE;
        g_nRunScriptVar = bCancelled == FALSE;
        g_pVirtualMachine->RunScript(&m_sRunScript, 0, 0);
        m_sRunScript = "";
        g_pAppManager->GetClientExoApp()->GetInGameGui()->m_bTransitionScriptRunning = FALSE;
    }
    if (m_bPlaySound && g_pAppManager->GetClientExoApp()->GetPausedByCombat() != 0)
        g_pAppManager->GetClientExoApp()->GetSWCMessage()->SendPlayerToServerInput_TogglePauseRequest();
    if (m_bPlaySound)
    {
        GetManager()->PlayGuiSound(CSWGuiManager::GUISOUND_PARTY_ACCEPT);
        g_pExoSound->SetSoundMode(CExoSound::CEXOSOUND_MODE_GENERIC);
        g_pAppManager->GetClientExoApp()->SetInputClass(INPUT_CLASS_GAME, TRUE);
        SetToBeRemoved(FALSE);
    }
}
// PC 0x0071E9C0 GOG 0x0071E720 Xbox 0x000F1180
void CSWGuiPartySelection::ConfirmPartySelection(CSWGuiControl*)
{
    CGuiInGame* pInGame = g_pAppManager->GetClientExoApp()->GetInGameGui();
    if (pInGame->m_pMessageBox->m_bAccepted != 0)
    {
        AcceptParty(FALSE);
        g_pAppManager->GetClientExoApp()->SetInputClass(INPUT_CLASS_GAME, TRUE);
#ifndef _XBOX
        g_pAppManager->GetClientExoApp()->GetInGameGui()->m_pPartySelection = 0;
#endif
        SetToBeRemoved(TRUE);
    }
}

#ifndef _XBOX
// PC 0x0071EA40 GOG 0x0071E7A0
void CSWGuiPartySelection::SetAddRemoveLabel(BOOL bAdd)
{
    CSWGuiTextParams* pButtonLabel;
    if (bAdd)
    {
        m_aLabels[LABEL_ADD_REMOVE].m_cText.m_cParams.SetStrRef(STRREF_ADD);
        pButtonLabel = &m_btnAccept.m_cText.m_cParams;
        pButtonLabel->SetStrRef(STRREF_ADD);
    }
    else
    {
        m_aLabels[LABEL_ADD_REMOVE].m_cText.m_cParams.SetStrRef(STRREF_REMOVE);
        pButtonLabel = &m_btnAccept.m_cText.m_cParams;
        pButtonLabel->SetStrRef(STRREF_REMOVE);
    }
    if ((!bAdd || m_nSelectedCount < MAX_SELECTED_NPCS) && m_bCanChangeParty)
    {
        pButtonLabel->SetDefaultColor(CGuiInGame::COLOR_NEW_TEXT);
        m_btnAccept.m_cBorder.m_cParams.m_vColor = CGuiInGame::COLOR_NEW_GREEN;
    }
    else
    {
        pButtonLabel->SetDefaultColor(CGuiInGame::COLOR_NEW_GREEN);
        m_btnAccept.m_cBorder.m_cParams.m_vColor = CGuiInGame::DISABLED_TEXT;
    }
}
#endif
// PC 0x0071EB00 GOG 0x0071E860 Xbox 0x000F11E0
void CSWGuiPartySelection::UpdateVisibleCharacters()
{
    CSWPartyTable* pPartyTable = g_pAppManager->GetServerExoApp()->GetPartyTable();
    CSWGuiPartySelectionButton* pShared;
    if (pPartyTable->GetIsNPCAvailable(NPC_HANHARR))
    {
        m_aPartyMembers[NPC_MIRA].m_lblCharacter.SetShown(FALSE);
        m_aPartyMembers[NPC_MIRA].m_lblNotAvailable.SetShown(FALSE);
        m_aPartyMembers[NPC_MIRA].m_btnNPC.SetShown(FALSE);
        m_aPartyMembers[NPC_MIRA].m_bHidden = TRUE;
        m_aPartyMembers[NPC_HANHARR].m_lblCharacter.SetShown(TRUE);
        m_aPartyMembers[NPC_HANHARR].m_lblNotAvailable.SetShown(TRUE);
        pShared = &m_aPartyMembers[NPC_HANHARR].m_btnNPC;
        pShared->SetShown(TRUE);
        m_aPartyMembers[NPC_HANHARR].m_bHidden = FALSE;
        m_aPartyMembers[NPC_HK_47].m_btnNPC.SetMoveToControl(2, pShared);
#ifdef _XBOX
        m_aPartyMembers[NPC_ATTON].m_btnNPC.SetMoveToControl(0, pShared);
#else
        m_aPartyMembers[NPC_ATTON].m_btnNPC.SetMoveToControl(0, &m_btnDone);
#endif
        m_aPartyMembers[NPC_T3_M4].m_btnNPC.SetMoveToControl(1, pShared);
        m_aPartyMembers[NPC_VISAS].m_btnNPC.SetMoveToControl(3, pShared);
#ifdef _XBOX
        pShared->SetMoveToControl(2, &m_aPartyMembers[NPC_ATTON].m_btnNPC);
#else
        pShared->SetMoveToControl(2, &m_btnDone);
#endif
        pShared->SetMoveToControl(0, &m_aPartyMembers[NPC_HK_47].m_btnNPC);
        pShared->SetMoveToControl(1, &m_aPartyMembers[NPC_VISAS].m_btnNPC);
        pShared->SetMoveToControl(3, &m_aPartyMembers[NPC_T3_M4].m_btnNPC);
    }
    else
    {
        m_aPartyMembers[NPC_HANHARR].m_btnNPC.SetShown(FALSE);
        m_aPartyMembers[NPC_HANHARR].m_lblCharacter.SetShown(FALSE);
        m_aPartyMembers[NPC_HANHARR].m_lblNotAvailable.SetShown(FALSE);
        m_aPartyMembers[NPC_HANHARR].m_bHidden = TRUE;
        pShared = &m_aPartyMembers[NPC_MIRA].m_btnNPC;
        pShared->SetShown(TRUE);
        m_aPartyMembers[NPC_MIRA].m_lblCharacter.SetShown(TRUE);
        m_aPartyMembers[NPC_MIRA].m_lblNotAvailable.SetShown(TRUE);
        m_aPartyMembers[NPC_MIRA].m_bHidden = FALSE;
        m_aPartyMembers[NPC_HK_47].m_btnNPC.SetMoveToControl(2, pShared);
#ifdef _XBOX
        m_aPartyMembers[NPC_ATTON].m_btnNPC.SetMoveToControl(0, pShared);
#else
        m_aPartyMembers[NPC_ATTON].m_btnNPC.SetMoveToControl(0, &m_btnDone);
#endif
        m_aPartyMembers[NPC_T3_M4].m_btnNPC.SetMoveToControl(1, pShared);
        m_aPartyMembers[NPC_VISAS].m_btnNPC.SetMoveToControl(3, pShared);
#ifdef _XBOX
        pShared->SetMoveToControl(2, &m_aPartyMembers[NPC_ATTON].m_btnNPC);
#else
        pShared->SetMoveToControl(2, &m_btnDone);
#endif
        pShared->SetMoveToControl(0, &m_aPartyMembers[NPC_HK_47].m_btnNPC);
        pShared->SetMoveToControl(1, &m_aPartyMembers[NPC_VISAS].m_btnNPC);
        pShared->SetMoveToControl(3, &m_aPartyMembers[NPC_T3_M4].m_btnNPC);
    }
    if (pPartyTable->GetIsNPCAvailable(NPC_DISCIPLE))
    {
        m_aPartyMembers[NPC_HANDMAIDEN].m_btnNPC.SetShown(FALSE);
        m_aPartyMembers[NPC_HANDMAIDEN].m_lblCharacter.SetShown(FALSE);
        m_aPartyMembers[NPC_HANDMAIDEN].m_lblNotAvailable.SetShown(FALSE);
        m_aPartyMembers[NPC_HANDMAIDEN].m_bHidden = TRUE;
        pShared = &m_aPartyMembers[NPC_DISCIPLE].m_btnNPC;
        pShared->SetShown(TRUE);
        m_aPartyMembers[NPC_DISCIPLE].m_lblCharacter.SetShown(TRUE);
        m_aPartyMembers[NPC_DISCIPLE].m_lblNotAvailable.SetShown(TRUE);
        m_aPartyMembers[NPC_DISCIPLE].m_bHidden = FALSE;
        m_aPartyMembers[NPC_CANDEROUS].m_btnNPC.SetMoveToControl(2, pShared);
        m_aPartyMembers[NPC_KREIA].m_btnNPC.SetMoveToControl(0, pShared);
        m_aPartyMembers[NPC_G0T0].m_btnNPC.SetMoveToControl(1, pShared);
        m_aPartyMembers[NPC_G0T0].m_btnNPC.SetMoveToControl(3, pShared);
        pShared->SetMoveToControl(0, &m_aPartyMembers[NPC_CANDEROUS].m_btnNPC);
        pShared->SetMoveToControl(2, &m_aPartyMembers[NPC_KREIA].m_btnNPC);
        pShared->SetMoveToControl(1, &m_aPartyMembers[NPC_G0T0].m_btnNPC);
        pShared->SetMoveToControl(3, &m_aPartyMembers[NPC_G0T0].m_btnNPC);
    }
    else
    {
        m_aPartyMembers[NPC_DISCIPLE].m_btnNPC.SetShown(FALSE);
        m_aPartyMembers[NPC_DISCIPLE].m_lblCharacter.SetShown(FALSE);
        m_aPartyMembers[NPC_DISCIPLE].m_lblNotAvailable.SetShown(FALSE);
        m_aPartyMembers[NPC_DISCIPLE].m_bHidden = TRUE;
        pShared = &m_aPartyMembers[NPC_HANDMAIDEN].m_btnNPC;
        pShared->SetShown(TRUE);
        m_aPartyMembers[NPC_HANDMAIDEN].m_lblCharacter.SetShown(TRUE);
        m_aPartyMembers[NPC_HANDMAIDEN].m_lblNotAvailable.SetShown(TRUE);
        m_aPartyMembers[NPC_HANDMAIDEN].m_bHidden = FALSE;
        m_aPartyMembers[NPC_CANDEROUS].m_btnNPC.SetMoveToControl(2, pShared);
        m_aPartyMembers[NPC_KREIA].m_btnNPC.SetMoveToControl(0, pShared);
        m_aPartyMembers[NPC_G0T0].m_btnNPC.SetMoveToControl(1, pShared);
        m_aPartyMembers[NPC_G0T0].m_btnNPC.SetMoveToControl(3, pShared);
        pShared->SetMoveToControl(0, &m_aPartyMembers[NPC_CANDEROUS].m_btnNPC);
        pShared->SetMoveToControl(2, &m_aPartyMembers[NPC_KREIA].m_btnNPC);
        pShared->SetMoveToControl(1, &m_aPartyMembers[NPC_G0T0].m_btnNPC);
        pShared->SetMoveToControl(3, &m_aPartyMembers[NPC_G0T0].m_btnNPC);
    }
}
#ifndef _XBOX
inline CSWGuiPartySelectionButton::CSWGuiPartySelectionButton()
{
    m_bPartySelected = FALSE;
}
#endif
// PC 0x0071F6C0 GOG 0x0071EB00
inline CSWGuiPartySelectionData::CSWGuiPartySelectionData()
{
}
// PC 0x0071EDA0 GOG 0x0071DCB0 Xbox 0x000F23B0
inline CSWGuiPartySelectionData::~CSWGuiPartySelectionData()
{
}
// PC 0x0071F730 GOG 0x0071FD30 Xbox 0x000F21E0
void CSWGuiPartySelection::HandleInputEvent(int nEvent, BOOL bPressed)
{
    if (bPressed)
    {
        switch (nEvent)
        {
        case 40:
        case 46:
            m_pManager->PlayGuiSound(CSWGuiManager::GUISOUND_CLICK);
            if ((!m_bPlaySound && !m_bForcedNPC) || m_bAllowCancel)
            {
                for (int nNPC = 0; nNPC < 12; nNPC++)
#ifdef _XBOX
                    SetButtonToggled(m_aPartyMembers[nNPC].m_btnNPC, m_aPartyMembers[nNPC].m_nPartyIndex != -1);
#else
                    m_aPartyMembers[nNPC].m_btnNPC.SetSelected(m_aPartyMembers[nNPC].m_nPartyIndex != -1);
#endif
                AcceptParty(TRUE);
            }
            else
            {
                CClientExoApp* pClientExoApp = g_pAppManager->GetClientExoApp();
                CGuiInGame* pInGameGui = pClientExoApp->GetInGameGui();
                CSWGuiMessageBox* pMessageBox = pInGameGui->m_pMessageBox;
                pMessageBox->SetAllowCancel(FALSE);
                pMessageBox->SetCallback(NULL, 0, NULL);
                pMessageBox->SetMessage(STRREF_CANNOT_CANCEL);
                m_pManager->AddPanel(pMessageBox, CSWGuiManager::PANEL_MODE_BACKGROUND, TRUE);
            }
            break;
        case GUIEVENT_ACCEPT:
            OnDone(NULL);
            return;
#ifdef _XBOX
        case GUIEVENT_PREVIOUS:
        case GUIEVENT_NEXT:
            if (!m_bPlaySound)
            {
                m_bSwitchingPanel = TRUE;
                OnDone(NULL);
                if (!m_bPartyAccepted)
                    return;
            }
            break;
#endif
        }
    }
    CSWGuiPanel::HandleInputEvent(nEvent, bPressed);
}
// PC 0x0071F820 GOG 0x0071FE20
#ifdef _XBOX
void CSWGuiPartySelection::OnPanelAdded()  // Xbox 0x000F1470
{
    CServerExoApp* pServer = g_pAppManager->GetServerExoApp();
    CClientExoApp* pClient = g_pAppManager->GetClientExoApp();
    CSWParty* pParty = pClient->GetSWParty();
    CSWPartyTable* pPartyTable = pServer->GetPartyTable();
    int nFirstAvailable = -1;
    BOOL bUnescapable = pServer->GetCreatureByGameObjectID(pServer->GetPlayerCreatureId())->GetArea()->m_bUnescapable;
    m_bCanChangeParty = !bUnescapable || m_bPlaySound;
    m_nCannotChangeStrRef = STRREF_CANNOT_CHANGE_PARTY;
    CSWSCreature* pPC = (CSWSCreature*)g_pAppManager->GetServerExoApp()->GetGameObject(
        g_pAppManager->GetServerExoApp()->GetFirstPCObject());
    if (pPC != NULL && !pPC->m_bPlayerCreated)
    {
        m_bCanChangeParty = FALSE;
        m_nCannotChangeStrRef = STRREF_CANNOT_CHANGE_PARTY;
    }
    if (m_bCanChangeParty && !g_pAppManager->GetClientExoApp()->GetSWParty()->IsPartyHealthy())
    {
        m_bCanChangeParty = FALSE;
        m_nCannotChangeStrRef = STRREF_CANNOT_CHANGE_UNCONSCIOUS;
    }
    if (m_bCanChangeParty && g_pAppManager->GetClientExoApp()->GetSWParty()->IsPartyInCombat())
    {
        m_bCanChangeParty = FALSE;
        m_nCannotChangeStrRef = STRREF_CANNOT_CHANGE_COMBAT;
    }
    if (m_bPlaySound)
    {
        m_bCanChangeParty = TRUE;
        m_nCannotChangeStrRef = STRREF_CANNOT_CHANGE_PARTY;
    }
    if ((m_bForcedNPC || m_bPlaySound) && !m_bAllowCancel)
        m_lblBack.m_cText.m_cParams.SetColor(CGuiInGame::DISABLED_TEXT);
    else
        m_lblBack.m_cText.m_cParams.SetColor(CGuiInGame::COLOR_NEW_HIGHLIGHT);
    if (m_bForcedNPC)
        m_nSelectedCount = 0;
    else
    {
        int nMembers = pPartyTable->m_nNumMembers;
        m_nSelectedCount = nMembers;
    }
    pPartyTable->AddGameInProgress();
    UpdateVisibleCharacters();
    for (int nPuppet = 0; nPuppet < 3; nPuppet++)
        pPartyTable->SavePuppet(nPuppet, FALSE);
    for (int nNPC = 0; nNPC < CSWPartyTable::MAX_NPCS; nNPC++)
    {
        CResRef cPortrait;
        SetButtonToggled(m_aPartyMembers[nNPC].m_btnNPC, FALSE);
        if (pPartyTable->GetIsNPCAvailable(nNPC))
        {
            if (nFirstAvailable == -1)
                nFirstAvailable = nNPC;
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
                    cPortrait = pCreature->GetPortraitBasedOnAlignment();
                m_aPartyMembers[nNPC].m_bSpawned = 0;
            }
            m_aPartyMembers[nNPC].m_bSelectable = 1;
            if (pPartyTable->GetIsMember(nNPC))
            {
                OBJECT_ID oidClient = pClient->ServerToClientObjectId(oidNPC);
                m_aPartyMembers[nNPC].m_nPartyIndex = pParty->GetIndex(oidClient);
                if (m_aPartyMembers[nNPC].m_nPartyIndex == -1)
                {
                    CExoString sError;
                    sError.Format("While creating the party select screen, NPC %d's ID is Out of Synch with what's in the Client Side Party Table.", nNPC);
                }
            }
            else
                m_aPartyMembers[nNPC].m_nPartyIndex = -1;
            if (m_bForcedNPC)
            {
                if (m_aPartyMembers[nNPC].m_bForced != 0)
                {
                    SetButtonToggled(m_aPartyMembers[nNPC].m_btnNPC, TRUE);
                    m_nSelectedCount++;
                    m_aPartyMembers[nNPC].m_bSelectable = 0;
                }
            }
            else if (pPartyTable->GetIsMember(nNPC))
                SetButtonToggled(m_aPartyMembers[nNPC].m_btnNPC, TRUE);
            if (pPartyTable->GetNPCSelectability(nNPC))
                m_aPartyMembers[nNPC].m_lblCharacter.m_cBorder.m_cParams.m_fHilightAlpha = 1.0f;
            else
            {
                m_aPartyMembers[nNPC].m_lblCharacter.m_cBorder.m_cParams.m_fHilightAlpha = 0.25f;
                m_aPartyMembers[nNPC].m_bSelectable = 0;
            }
            if (!m_aPartyMembers[nNPC].m_bHidden)
            {
                m_aPartyMembers[nNPC].m_lblCharacter.SetShown(TRUE);
                m_aPartyMembers[nNPC].m_lblNotAvailable.SetShown(FALSE);
            }
            m_aPartyMembers[nNPC].m_lblCharacter.m_cBorder.m_cParams.SetFillImage(cPortrait, FALSE);
        }
        else
        {
            m_aPartyMembers[nNPC].m_bSelectable = 0;
            m_aPartyMembers[nNPC].m_bSpawned = 1;
            m_aPartyMembers[nNPC].m_nPartyIndex = -1;
            if (!m_aPartyMembers[nNPC].m_bHidden)
            {
                m_aPartyMembers[nNPC].m_lblNotAvailable.SetShown(TRUE);
                m_aPartyMembers[nNPC].m_lblCharacter.SetShown(FALSE);
            }
        }
    }
    UpdateCount();
    pPartyTable->RemoveGameInProgress();
    if (!m_bCanChangeParty)
    {
        m_lblBack.SetShown(FALSE);
        m_lblB.SetShown(FALSE);
        m_aLabels[1].SetShown(FALSE);
        m_aLabels[LABEL_ADD_REMOVE].SetShown(FALSE);
    }
    else
    {
        m_lblBack.SetShown(TRUE);
        m_lblB.SetShown(TRUE);
        m_aLabels[1].SetShown(TRUE);
        m_aLabels[LABEL_ADD_REMOVE].SetShown(TRUE);
    }
    SetActiveControl(&m_aPartyMembers[0].m_btnNPC, FALSE);
    g_pAppManager->GetClientExoApp()->ShowTutorialWindow(
        CClientExoApp::TUTORIAL_PARTY_SELECTION, OBJECT_INVALID, OBJECT_INVALID, 0);
    m_bPartyAccepted = FALSE;
    m_bSwitchingPanel = FALSE;
}
#else
void CSWGuiPartySelection::OnPanelAdded()
{
    CServerExoApp* pServer = g_pAppManager->GetServerExoApp();
    CClientExoApp* pClient = g_pAppManager->GetClientExoApp();
    CSWParty* pParty = pClient->GetSWParty();
    CSWPartyTable* pPartyTable = pServer->GetPartyTable();
    int nFirstAvailable = -1;
    BOOL bUnescapable = pServer->GetCreatureByGameObjectID(pServer->GetPlayerCreatureId())->GetArea()->m_bUnescapable;
    m_bCanChangeParty = !bUnescapable || m_bPlaySound;
    m_nCannotChangeStrRef = STRREF_CANNOT_CHANGE_PARTY;
    CSWSCreature* pPC = (CSWSCreature*)g_pAppManager->m_pServerExoApp->GetGameObject(
        g_pAppManager->GetServerExoApp()->GetFirstPCObject());
    if (pPC != NULL && !pPC->m_bPlayerCreated)
    {
        m_bCanChangeParty = FALSE;
        m_nCannotChangeStrRef = STRREF_CANNOT_CHANGE_PARTY;
    }
    if (m_bCanChangeParty && !g_pAppManager->GetClientExoApp()->GetSWParty()->IsPartyHealthy())
    {
        m_bCanChangeParty = FALSE;
        m_nCannotChangeStrRef = STRREF_CANNOT_CHANGE_UNCONSCIOUS;
    }
    if (m_bCanChangeParty && g_pAppManager->GetClientExoApp()->GetSWParty()->IsPartyInCombat())
    {
        m_bCanChangeParty = FALSE;
        m_nCannotChangeStrRef = STRREF_CANNOT_CHANGE_COMBAT;
    }
    if (m_bPlaySound)
    {
        m_bCanChangeParty = TRUE;
        m_nCannotChangeStrRef = STRREF_CANNOT_CHANGE_PARTY;
    }
    if ((m_bForcedNPC || m_bPlaySound) && !m_bAllowCancel)
    {
        m_btnBack.m_cText.m_cParams.SetDefaultColor(CGuiInGame::COLOR_NEW_GREEN);
        m_btnBack.m_cBorder.m_cParams.m_vColor = CGuiInGame::DISABLED_TEXT;
    }
    else
    {
        m_btnBack.m_cText.m_cParams.SetDefaultColor(CGuiInGame::COLOR_NEW_TEXT);
        m_btnBack.m_cBorder.m_cParams.m_vColor = CGuiInGame::COLOR_NEW_GREEN;
    }
    if (m_bForcedNPC)
        m_nSelectedCount = 0;
    else
    {
        int nMembers = pPartyTable->m_nNumMembers;
        m_nSelectedCount = nMembers;
    }
    pPartyTable->AddGameInProgress();
    UpdateVisibleCharacters();
    for (int nPuppet = 0; nPuppet < 3; nPuppet++)
        pPartyTable->SavePuppet(nPuppet, FALSE);
    for (int nNPC = 0; nNPC < CSWPartyTable::MAX_NPCS; nNPC++)
    {
        CResRef cPortrait;
        m_aPartyMembers[nNPC].m_btnNPC.SetSelected(0);
        if (pPartyTable->GetIsNPCAvailable(nNPC))
        {
            if (nFirstAvailable == -1)
                nFirstAvailable = nNPC;
            OBJECT_ID oidNPC = pPartyTable->GetNPCObject(nNPC, FALSE, TRUE);
            CSWSCreature* pCreature = pServer->GetCreatureByGameObjectID(oidNPC);
            if (pCreature != NULL)
            {
                pPartyTable->SaveMember(nNPC, FALSE);
                cPortrait = pCreature->GetPortraitBasedOnAlignment();
                m_aPartyMembers[nNPC].m_bSpawned = 1;
            }
            else
            {
                oidNPC = pPartyTable->GetNPCObject(nNPC, TRUE, TRUE);
                pCreature = pServer->GetCreatureByGameObjectID(oidNPC);
                if (pCreature != NULL)
                    cPortrait = pCreature->GetPortraitBasedOnAlignment();
                m_aPartyMembers[nNPC].m_bSpawned = 0;
            }
            m_aPartyMembers[nNPC].m_bSelectable = 1;
            if (pPartyTable->GetIsMember(nNPC))
            {
                OBJECT_ID oidClient = pClient->ServerToClientObjectId(oidNPC);
                m_aPartyMembers[nNPC].m_nPartyIndex = pParty->GetIndex(oidClient);
                if (m_aPartyMembers[nNPC].m_nPartyIndex == -1)
                {
                    CExoString sError;
                    sError.Format("While creating the party select screen, NPC %d's ID is Out of Synch with what's in the Client Side Party Table.", nNPC);
                }
            }
            else
                m_aPartyMembers[nNPC].m_nPartyIndex = -1;
            if (m_bForcedNPC)
            {
                if (m_aPartyMembers[nNPC].m_bForced != 0)
                {
                    m_aPartyMembers[nNPC].m_btnNPC.SetSelected(1);
                    m_nSelectedCount++;
                    m_aPartyMembers[nNPC].m_bSelectable = 0;
                }
            }
            else if (pPartyTable->GetIsMember(nNPC))
                m_aPartyMembers[nNPC].m_btnNPC.SetSelected(1);
            if (pPartyTable->GetNPCSelectability(nNPC))
                m_aPartyMembers[nNPC].m_lblCharacter.m_cBorder.m_cParams.m_fHilightAlpha = 1.0f;
            else
            {
                m_aPartyMembers[nNPC].m_lblCharacter.m_cBorder.m_cParams.m_fHilightAlpha = 0.25f;
                m_aPartyMembers[nNPC].m_bSelectable = 0;
            }
            if (!m_aPartyMembers[nNPC].m_bHidden)
            {
                m_aPartyMembers[nNPC].m_lblCharacter.SetShown(TRUE);
                m_aPartyMembers[nNPC].m_lblNotAvailable.SetShown(FALSE);
            }
            m_aPartyMembers[nNPC].m_lblCharacter.m_cBorder.m_cParams.SetFillImage(cPortrait, FALSE);
        }
        else
        {
            m_aPartyMembers[nNPC].m_bSelectable = 0;
            m_aPartyMembers[nNPC].m_bSpawned = 1;
            m_aPartyMembers[nNPC].m_nPartyIndex = -1;
            if (!m_aPartyMembers[nNPC].m_bHidden)
            {
                m_aPartyMembers[nNPC].m_lblNotAvailable.SetShown(TRUE);
                m_aPartyMembers[nNPC].m_lblCharacter.SetShown(FALSE);
            }
        }
    }
    UpdateCount();
    pPartyTable->RemoveGameInProgress();
    if (nFirstAvailable != -1)
    {
        SetActiveControl(&m_aPartyMembers[nFirstAvailable].m_btnNPC, FALSE);
        OnEnter(&m_aPartyMembers[nFirstAvailable].m_btnNPC);
    }
    else
        SetActiveControl(&m_btnBack, FALSE);
    CSWGuiPanel::OnPanelAdded();
    g_pAppManager->GetClientExoApp()->ShowTutorialWindow(
        CClientExoApp::TUTORIAL_PARTY_SELECTION, OBJECT_INVALID, OBJECT_INVALID, 0);
    g_pAppManager->GetClientExoApp()->GetInGameGui()->EnableCharacterChangeButtons(FALSE);
}
#endif
// PC 0x0071FDE0 GOG 0x0071F420 Xbox 0x000F2430
CSWGuiPartySelection::CSWGuiPartySelection(CSWGuiManager* pManager)
    : CSWGuiPanel(pManager)
{
    CExoString sName;
    m_bForcedNPC = FALSE;
#ifdef _XBOX
    StartLoadFromLayout("partyselect_x");
#else
    {
        CResRef cLayout("partyselect_p");
        StartLoadFromLayout(cLayout);
    }
#endif
    for (int nNPC = 0; nNPC < 12; nNPC++)
    {
        sName.Format("LBL_NA%d", nNPC);
        InitControl(m_aPartyMembers[nNPC].m_lblNotAvailable, sName, TRUE);
        sName.Format("LBL_CHAR%d", nNPC);
        InitControl(m_aPartyMembers[nNPC].m_lblCharacter, sName, TRUE);
        sName.Format("BTN_NPC%d", nNPC);
        InitControl(m_aPartyMembers[nNPC].m_btnNPC, sName, TRUE);
        m_aPartyMembers[nNPC].m_btnNPC.AddEvent(CSWGuiControl::EVENT_SELECT, this,
            (CSWGuiEventHandler)&CSWGuiPartySelection::OnToggled);
        m_aPartyMembers[nNPC].m_btnNPC.AddEvent(CSWGuiControl::EVENT_ENTER, this,
            (CSWGuiEventHandler)&CSWGuiPartySelection::OnEnter);
        m_aPartyMembers[nNPC].m_btnNPC.AddEvent(CSWGuiControl::EVENT_EXIT, this,
            (CSWGuiEventHandler)&CSWGuiPartySelection::OnExit);
#ifdef _XBOX
        m_aPartyMembers[nNPC].m_btnNPC.m_nIndex = (int)&m_aPartyMembers[nNPC];
#else
        m_aPartyMembers[nNPC].m_btnNPC.SetPartyData(&m_aPartyMembers[nNPC]);
#endif
        m_aPartyMembers[nNPC].m_btnNPC.m_cHilite.m_cParams.m_vColor = CGuiInGame::COLOR_NEW_HIGHLIGHT;
        m_aPartyMembers[nNPC].m_btnNPC.m_cHilite.m_cParams.SetPulsingAlpha(TRUE, 1, 0);
#ifdef _XBOX
        m_aPartyMembers[nNPC].m_btnNPC.m_nToggleEvent = -1;
        m_aPartyMembers[nNPC].m_btnNPC.m_cToggleBorder.m_cParams.m_vColor = CGuiInGame::COLOR_GREEN;
        m_aPartyMembers[nNPC].m_btnNPC.m_cToggleHilite.m_cParams.m_vColor = CGuiInGame::COLOR_GREEN;
        m_aPartyMembers[nNPC].m_btnNPC.m_cToggleHilite.m_cParams.SetPulsingAlpha(TRUE, 1, 0);
#endif
        m_aPartyMembers[nNPC].m_bForced = 0;
        m_aPartyMembers[nNPC].m_nNPC = nNPC;
        m_aPartyMembers[nNPC].m_pCreature = NULL;
        m_aPartyMembers[nNPC].m_bHidden = FALSE;
    }
    InitControl(m_lblCount, "LBL_COUNT", TRUE);
    InitControl(m_lblNPCName, "LBL_NPC_NAME", TRUE);
    InitControl(m_lblNPCLevel, "LBL_NPC_LEVEL", TRUE);
#ifdef _XBOX
    InitControl(m_lblB, "LBL_B", TRUE);
    InitControl(m_lblBack, "LBL_BACK", TRUE);
    InitControl(m_alblBar[0], "LBL_BAR1", TRUE);
    InitControl(m_alblBar[1], "LBL_BAR2", TRUE);
    InitControl(m_alblBar[2], "LBL_BAR3", TRUE);
    InitControl(m_alblBar[3], "LBL_BAR4", TRUE);
    InitControl(m_alblBar[4], "LBL_BAR5", TRUE);
    InitControl(m_alblBar[5], "LBL_BAR6", TRUE);
#endif
    InitControl(m_lbl3D, "LBL_3D", TRUE);
    InitControl(m_aLabels[LABEL_TITLE], "LBL_TITLE", TRUE);
    InitControl(m_aLabels[LABEL_AVAILABLE], "LBL_AVAILABLE", TRUE);
    InitControl(m_aLabels[LABEL_BEVEL_L], "LBL_BEVEL_L", TRUE);
    InitControl(m_aLabels[LABEL_BEVEL_M], "LBL_BEVEL_M", TRUE);
#ifdef _XBOX
    InitControl(m_aLabels[1], "LBL_A", TRUE);
    InitControl(m_aLabels[LABEL_ADD_REMOVE], "LBL_ACCEPT", TRUE);
    InitControl(m_lblStart, "LBL_Start", TRUE);
    InitControl(m_lblExit, "LBL_Exit", TRUE);
#else
    InitControl(m_btnDone, "BTN_DONE", TRUE);
    InitControl(m_btnBack, "BTN_BACK", TRUE);
    InitControl(m_btnAccept, "BTN_ACCEPT", TRUE);
    InitControl(m_alblBar[0], "LBL_BAR1", TRUE);
    InitControl(m_alblBar[1], "LBL_BAR2", TRUE);
    InitControl(m_alblBar[2], "LBL_BAR3", TRUE);
    InitControl(m_alblBar[3], "LBL_BAR4", TRUE);
    InitControl(m_alblBar[4], "LBL_BAR5", TRUE);
    InitControl(m_lblNameBack, "LBL_NAMEBACK", TRUE);
#endif
    CAurCamera* pCamera = m_lbl3D.m_cScene.m_pCamera;
    CAurScene* pScene = m_lbl3D.m_cScene.m_pScene;
    if (g_bDo3DGUIs)
    {
        pScene->SpawnRoom("gui3D_room", Vector(), Quaternion(0, 0, 0, 1));
        CAurObject* pLight = m_lbl3D.m_cScene.AddModel("charrec_light", -1);
        if (pLight != NULL)
        {
            pCamera->AttachToObject(pLight, "camerahook", Gob::ATTACH_TRANSLATE);
            pCamera->SetViewAngle(22.726f);
        }
        m_lbl3D.SetShown(FALSE);
    }
    StopLoadFromLayout();
    m_aLabels[LABEL_BEVEL_R].m_cBorder.m_cParams.m_fRotation = 180.0f;
#ifdef _XBOX
    m_bCanChangeParty = TRUE;
    m_bPlaySound = FALSE;
    m_bAllowCancel = FALSE;
    m_nCannotChangeStrRef = STRREF_CANNOT_CHANGE_PARTY;
    m_bPartyAccepted = FALSE;
    m_bSwitchingPanel = FALSE;
#else
    m_btnDone.AddEvent(CSWGuiControl::EVENT_SELECT, this,
        (CSWGuiEventHandler)&CSWGuiPartySelection::OnDone);
    m_btnBack.SetFocusable(FALSE);
    m_btnBack.AddEvent(CSWGuiControl::EVENT_SELECT, this,
        (CSWGuiEventHandler)&CSWGuiPanel::OnBButtonPressed);
    m_btnAccept.SetFocusable(FALSE);
    m_btnAccept.AddEvent(CSWGuiControl::EVENT_SELECT, this,
        (CSWGuiEventHandler)&CSWGuiPartySelection::OnToggled);
    m_pSelectedData = NULL;
    m_btnDone.SetFocusable(FALSE);
    m_bCanChangeParty = TRUE;
    m_bPlaySound = FALSE;
    m_bAllowCancel = FALSE;
    m_nCannotChangeStrRef = STRREF_CANNOT_CHANGE_PARTY;
#endif
}

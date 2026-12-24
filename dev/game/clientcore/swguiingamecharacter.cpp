#include "exobase.h"
#include "aurcamera.h"
#include "appmanager.h"
#include "clientexoapp.h"
#include "guiingame.h"
#include "swguiingame.h"
#include "swparty.h"
#include "serverexoapp.h"
#include "serverinfo.h"
#include "partytables.h"
#include "nwclass.h"
#include "nwccreaturestats.h"
#include "math3d.h"
#include "aurscene.h"
#include "nwccreatureappearance.h"
#include "swguiingamecharacter.h"
#include "swgui.h"
#include "swguilevelupchargen.h"
#include "nwccreature.h"
// PC 0x006AE980  Xbox 0x000E5290
void CSWGuiInGameCharacter::OnPanelRemoved()
{
    m_pShownCreature = NULL;
#ifndef _XBOX
    CSWGuiPanel::OnPanelRemoved();
#endif
}
// PC 0x006AE990  Xbox 0x000E5030
inline void CSWGuiInGameCharacter::SetModText(CSWGuiLabel& lblMod, int nMod)
{
    lblMod.m_cText.m_cParams.SetText(nMod > 0 ? CExoString("+") + nMod
                                              : CExoString(nMod));
}
// PC 0x006B0E40  Xbox 0x000E6960
CSWGuiInGameCharacter::CSWGuiInGameCharacter(CSWGuiManager* pManager)
    : CSWGuiPanel(pManager)
{
#ifndef _XBOX
    m_nSelectedNPC = CHARACTER_INDEX_PLAYER;
#endif
    StartLoadFromLayout("character");
    InitControl(m_lblName, "LBL_NAME", TRUE);
    InitControl(m_lblClass, "LBL_CLASS", TRUE);
    InitControl(m_lblClass1, "LBL_CLASS1", TRUE);
    InitControl(m_lblClass2, "LBL_CLASS2", TRUE);
    InitControl(m_lblLevel, "LBL_LEVEL", TRUE);
    InitControl(m_lblLevel1, "LBL_LEVEL1", TRUE);
    InitControl(m_lblLevel2, "LBL_LEVEL2", TRUE);
    InitControl(m_lblFortitude, "LBL_FORTITUDE", TRUE);
    InitControl(m_lblReflex, "LBL_REFLEX", TRUE);
    InitControl(m_lblWill, "LBL_WILL", TRUE);
    InitControl(m_lblFortitudeStat, "LBL_FORTITUDE_STAT", TRUE);
    InitControl(m_lblReflexStat, "LBL_REFLEX_STAT", TRUE);
    InitControl(m_lblWillStat, "LBL_WILL_STAT", TRUE);
    InitControl(m_lblExperience, "LBL_EXPERIENCE", TRUE);
    InitControl(m_lblExperienceStat, "LBL_EXPERIENCE_STAT", TRUE);
    InitControl(m_lblNextLevel, "LBL_NEXT_LEVEL", TRUE);
    InitControl(m_lblNeededXP, "LBL_NEEDED_XP", TRUE);
    InitControl(m_lblDefenseStat, "LBL_DEFENSE_STAT", TRUE);
    InitControl(m_lblForceStat, "LBL_FORCE_STAT", TRUE);
    InitControl(m_lblVitalityStat, "LBL_VITALITY_STAT", TRUE);
    InitControl(m_lblDefense, "LBL_DEFENSE", TRUE);
    InitControl(m_lblForce, "LBL_FORCE", TRUE);
    InitControl(m_lblVitality, "LBL_VITALITY", TRUE);
    InitControl(m_lblStr, "LBL_STR", TRUE);
    InitControl(m_lblStrength, "LBL_STRENGTH", TRUE);
    InitControl(m_lblStrMod, "LBL_STR_MOD", TRUE);
    InitControl(m_lblWis, "LBL_WIS", TRUE);
    InitControl(m_lblWisdom, "LBL_WISDOM", TRUE);
    InitControl(m_lblWisMod, "LBL_WIS_MOD", TRUE);
    InitControl(m_lblCha, "LBL_CHA", TRUE);
    InitControl(m_lblCharisma, "LBL_CHARISMA", TRUE);
    InitControl(m_lblChaMod, "LBL_CHA_MOD", TRUE);
    InitControl(m_lblInt, "LBL_INT", TRUE);
    InitControl(m_lblIntelligence, "LBL_INTELLIGENCE", TRUE);
    InitControl(m_lblIntMod, "LBL_INT_MOD", TRUE);
    InitControl(m_lblCon, "LBL_CON", TRUE);
    InitControl(m_lblConstitution, "LBL_CONSTITUTION", TRUE);
    InitControl(m_lblConMod, "LBL_CON_MOD", TRUE);
    InitControl(m_lblDex, "LBL_DEX", TRUE);
    InitControl(m_lblDexterity, "LBL_DEXTERITY", TRUE);
    InitControl(m_lblDexMod, "LBL_DEX_MOD", TRUE);
#ifdef _XBOX
    InitControl(m_lblXScripts, "LBL_X_SCRIPTS", TRUE);
    InitControl(m_lblX, "LBL_X", TRUE);
    InitControl(m_lblALevelUp, "LBL_A_LEVEL_UP", TRUE);
    InitControl(m_lblA, "LBL_A", TRUE);
    InitControl(m_lblAuto, "LBL_AUTO", TRUE);
    InitControl(m_lblY, "LBL_Y", TRUE);
    InitControl(m_viewCharacter, "LBL_3DCHAR", TRUE);
    InitControl(m_lblBevel, "LBL_BEVEL", TRUE);
    InitControl(m_lblBevel2, "LBL_BEVEL2", TRUE);
    InitControl(m_sldAlign, "SLD_ALIGN", TRUE);
    InitControl(m_lblExit, "LBL_EXIT", TRUE);
    InitControl(m_lblStart, "LBL_START", TRUE);
    InitControl(m_lblBlack, "LBL_BLACK", TRUE);
    InitControl(m_lblChangeChar, "LBL_CHANGECHAR", TRUE);
    InitControl(m_lblAdorn, "LBL_ADORN", TRUE);
    InitControl(m_lblMore, "LBL_MORE", TRUE);
    InitControl(m_lblLight, "LBL_LIGHT", TRUE);
    InitControl(m_lblDark, "LBL_DARK", TRUE);
    CExoString sName;
    for (int nGood = 0; nGood < EFFECT_ICON_CAPACITY; nGood++)
    {
        sName.Format("LBL_GOOD%d", nGood + 1);
        InitControl(m_lblGood[nGood], sName, TRUE);
        m_lblGood[nGood].SetShown(FALSE);
    }
    StopLoadFromLayout();
    m_lblMore.SetShown(FALSE);
    CAurCamera* pCamera = m_viewCharacter.m_cScene.m_pCamera;
    CAurScene* pScene = m_viewCharacter.m_cScene.m_pScene;
    if (g_bDo3DGUIs)
    {
        pScene->SpawnRoom("gui3D_room", Vector(), Quaternion(0, 0, 0, 1));
        CAurObject* pLight =
            m_viewCharacter.m_cScene.AddModel("charrec_light", -1);
        if (pLight != NULL)
        {
            pCamera->AttachToObject(pLight, "camerahook", Gob::ATTACH_TRANSLATE);
            pCamera->SetViewAngle(22.726f);
        }
    }
    m_pCreature = new CSWCCreature();
    m_pShownCreature = NULL;
    m_nShownAlignment = -1;
    m_pScriptSelect = new CSWGuiScriptSelect(m_pManager);
    CSWGuiTextParams* pText = &m_lblALevelUp.m_cText.m_cParams;
    pText->m_bPulsing = 1;
    pText = &m_lblAuto.m_cText.m_cParams;
    pText->m_bPulsing = 1;
#else
    InitControl(m_viewCharacter, "LBL_3DCHAR", TRUE);
    InitControl(m_lblBevel, "LBL_BEVEL", TRUE);
    InitControl(m_lblBevel2, "LBL_BEVEL2", TRUE);
    InitControl(m_sldAlign, "SLD_ALIGN", TRUE);
    InitControl(m_lblAdorn, "LBL_ADORN", TRUE);
    InitControl(m_lblMore, "LBL_MORE", TRUE);
    InitControl(m_lblLight, "LBL_LIGHT", TRUE);
    InitControl(m_lblDark, "LBL_DARK", TRUE);
    InitControl(m_btnAuto, "BTN_AUTO", TRUE);
    InitControl(m_btnLevelUp, "BTN_LEVELUP", TRUE);
    InitControl(m_btnChange1, "BTN_CHANGE1", TRUE);
    InitControl(m_btnChange2, "BTN_CHANGE2", TRUE);
    InitControl(m_btnExit, "BTN_EXIT", TRUE);
    InitControl(m_btnScripts, "BTN_SCRIPTS", TRUE);
    InitControl(m_btn3DChar, "BTN_3DCHAR", TRUE);
    InitControl(m_btnCharLeft, "BTN_CHARLEFT", TRUE);
    InitControl(m_btnCharRight, "BTN_CHARRIGHT", TRUE);
    CExoString sName;
    for (int nGood = 0; nGood < EFFECT_ICON_CAPACITY; nGood++)
    {
        sName.Format("LBL_GOOD%d", nGood + 1);
        InitControl(m_lblGood[nGood], sName, TRUE);
        m_lblGood[nGood].SetShown(FALSE);
    }
    StopLoadFromLayout();
    m_btnCharLeft.SetFocusable(FALSE);
    m_btnCharLeft.AddEvent(
        GUIEVENT_A_BUTTON, this,
        static_cast<CSWGuiHandler>(&CSWGuiInGameCharacter::OnSwitchLeft));
    m_btnCharRight.SetFocusable(FALSE);
    m_btnCharRight.AddEvent(
        GUIEVENT_A_BUTTON, this,
        static_cast<CSWGuiHandler>(&CSWGuiInGameCharacter::OnSwitchRight));
    m_btnCharRight.m_cBorder.m_cParams.m_fRotation = 180.0f;
    m_btnCharRight.m_cHilite.m_cParams.m_fRotation = 180.0f;
    m_lblMore.SetShown(FALSE);
    CAurCamera* pCamera = m_viewCharacter.m_cScene.m_pCamera;
    CAurScene* pScene = m_viewCharacter.m_cScene.m_pScene;
    m_btn3DChar.AddEvent(CSWGuiSpeedButton::EVENT_REPEAT_LEFT, this,
                         reinterpret_cast<CSWGuiHandler>(
                             &CSWGuiInGameCharacter::RotateCharacterLeft));
    m_btn3DChar.AddEvent(CSWGuiSpeedButton::EVENT_REPEAT_RIGHT, this,
                         reinterpret_cast<CSWGuiHandler>(
                             &CSWGuiInGameCharacter::RotateCharacterRight));
    m_btn3DChar.m_fRepeatDelay = 0.1f;
    m_btn3DChar.m_fRepeatRate = 0.1f;
    if (g_bDo3DGUIs)
    {
        pScene->SpawnRoom("gui3D_room", Vector(), Quaternion(0, 0, 0, 1));
        CAurObject* pLight =
            m_viewCharacter.m_cScene.AddModel("charrec_light", -1);
        if (pLight != NULL)
        {
            pCamera->AttachToObject(pLight, "camerahook", Gob::ATTACH_TRANSLATE);
            pCamera->SetViewAngle(22.726f);
        }
    }
    m_pCreature = new CSWCCreature();
    m_pShownCreature = NULL;
    m_nShownAlignment = -1;
    m_pScriptSelect = new CSWGuiScriptSelect(m_pManager);
    CSWGuiTextParams* pText = &m_btnLevelUp.m_cText.m_cParams;
    pText->m_bPulsing = 1;
    pText = &m_btnAuto.m_cText.m_cParams;
    pText->m_bPulsing = 1;
    m_btnAuto.SetFocusable(FALSE);
    m_btnAuto.AddEvent(
        GUIEVENT_A_BUTTON, this,
        reinterpret_cast<CSWGuiHandler>(&CSWGuiPanel::OnYButtonPressed));
    m_btnLevelUp.SetFocusable(FALSE);
    m_btnLevelUp.AddEvent(
        GUIEVENT_A_BUTTON, this,
        reinterpret_cast<CSWGuiHandler>(&CSWGuiPanel::OnAButtonPressed));
    m_btnChange1.SetFocusable(FALSE);
    m_btnChange1.AddEvent(
        GUIEVENT_A_BUTTON, this,
        static_cast<CSWGuiHandler>(&CSWGuiInGameCharacter::OnChangeCharacter));
    m_btnChange2.SetFocusable(FALSE);
    m_btnChange2.AddEvent(
        GUIEVENT_A_BUTTON, this,
        static_cast<CSWGuiHandler>(&CSWGuiInGameCharacter::OnChangeCharacter));
    m_btnExit.SetFocusable(FALSE);
    m_btnExit.AddEvent(
        GUIEVENT_A_BUTTON, this,
        reinterpret_cast<CSWGuiHandler>(&CSWGuiPanel::OnBButtonPressed));
    m_btnScripts.SetFocusable(FALSE);
    m_btnScripts.AddEvent(
        GUIEVENT_A_BUTTON, this,
        reinterpret_cast<CSWGuiHandler>(&CSWGuiPanel::OnXButtonPressed));
    m_sldAlign.SetFocusable(FALSE);
    m_btnChange1.SetToolTip(STRREF_CHANGE_CHARACTER, EVENT_NEXT_CHARACTER);
#ifndef _XBOX
    m_btnChange2.m_nToolTipStrRef = STRREF_CHANGE_CHARACTER;
#endif
#endif
}
// PC 0x006B2220  Xbox 0x000E7BF0
void CSWGuiInGameCharacter::OnPanelAdded()
{
#ifdef _XBOX
    SetStats();
    m_lblBlack.SetVisible(
        g_pAppManager->GetClientExoApp()->GetSWParty()->GetNumCharacters() > 1);
    m_lblChangeChar.SetVisible(
        g_pAppManager->GetClientExoApp()->GetSWParty()->GetNumCharacters() > 1);
#else
    m_nSelectedNPC = -1;
    m_btnChange1.m_nIndex = -2;
    m_btnChange2.m_nIndex = -2;
    SetStats();
    UpdatePortraits();
#endif
#ifndef _XBOX
    CSWGuiPanel::OnPanelAdded();
#endif
}

#ifdef _XBOX
void CSWGuiInGameCharacter::HandleInputEvent(int nEvent, int nState)  // PC 0x006B2250  Xbox 0x000E7C60
{
    g_pAppManager->m_pClientExoApp->GetSWParty()->GetCharacter(0);
    CClientExoApp* pClient;
    if (nState != 0)
    {
        pClient = g_pAppManager->GetClientExoApp();
        switch (nEvent)
        {
        case GUIEVENT_A_BUTTON:
            if (pClient->GetInGameGui()->m_LevelUpMode != 0 &&
                !pClient->GetCharacterChangeInProgress())
            {
                m_pManager->PlayGuiSound(CSWGuiManager::GUISOUND_CLICKED_DEFAULT);
                ShowLevelUpGUI(FALSE);
            }
            break;
        case GUIEVENT_X_BUTTON:
        {
            m_pManager->PlayGuiSound(CSWGuiManager::GUISOUND_CLICKED_DEFAULT);
            CSWCCreature* pLeader =
                g_pAppManager->GetClientExoApp()->GetSWParty()->GetCharacter(0);
            if (pLeader != NULL)
            {
                OBJECT_ID oidLeader = pLeader->m_nId;
                oidLeader = g_pAppManager->GetServerExoApp()
                                ->ClientToServerObjectId(oidLeader);
                m_pScriptSelect->SetCreatureID(oidLeader);
                m_pManager->AddPanel(m_pScriptSelect,
                                     SWGUI_PANEL_FLAG_PUSH_MODAL | SWGUI_PANEL_FLAG_MODAL, TRUE);
            }
            else
            {
                EXOXBOXASSERT(0);
            }
            break;
        }
        case GUIEVENT_Y_BUTTON:
            if (pClient->GetInGameGui()->m_LevelUpMode != 0 &&
                !pClient->GetCharacterChangeInProgress())
            {
                m_pManager->PlayGuiSound(CSWGuiManager::GUISOUND_CLICKED_DEFAULT);
                StartAutoLevelup();
            }
            break;
        case EVENT_NEXT_CHARACTER:
            m_pManager->PlayGuiSound(CSWGuiManager::GUISOUND_ENTERED_DEFAULT);
            pClient->ChangeCharacterToNextLivingPartyMember(FALSE, FALSE);
            break;
        case GUIEVENT_B_BUTTON:
        case GUIEVENT_START_BUTTON:
        case GUIEVENT_BACK_BUTTON:
            if (pClient->GetInGameGui()->HideSWInGameGui())
            {
                g_pAppManager->GetClientExoApp()->SetInputClass(INPUT_CLASS_GAME);
            }
            break;
        case GUIEVENT_RIGHT_STICK_LEFT:
            RotateCharacter(TRUE);
            break;
        case GUIEVENT_RIGHT_STICK_RIGHT:
            RotateCharacter(FALSE);
            break;
        }
    }
    return CSWGuiPanel::HandleInputEvent(nEvent, nState);
}
#else
void CSWGuiInGameCharacter::HandleInputEvent(int nEvent, int nState)  // PC 0x006B2250  Xbox 0x000E7C60
{
    g_pAppManager->GetClientExoApp()->GetSWParty()->GetCharacter(0);
    if (nState != 0)
    {
        switch (nEvent)
        {
        case GUIEVENT_A_BUTTON:
            if (g_pAppManager->GetClientExoApp()->GetInGameGui()
                        ->m_LevelUpMode != 0 &&
                !g_pAppManager->GetClientExoApp()
                        ->GetCharacterChangeInProgress())
            {
                m_pManager->PlayGuiSound(CSWGuiManager::GUISOUND_CLICKED_DEFAULT);
                ShowLevelUpGUI(FALSE);
            }
            break;
        case GUIEVENT_X_BUTTON:
        {
            m_pManager->PlayGuiSound(CSWGuiManager::GUISOUND_CLICKED_DEFAULT);
            CSWCCreature* pLeader =
                g_pAppManager->GetClientExoApp()->GetSWParty()->GetCharacter(0);
            if (pLeader != NULL)
            {
                OBJECT_ID oidLeader = pLeader->m_nId;
                oidLeader = g_pAppManager->m_pServerExoApp
                                ->ClientToServerObjectId(oidLeader);
                m_pScriptSelect->SetCreatureID(oidLeader);
                m_pManager->AddPanel(m_pScriptSelect,
                                     SWGUI_PANEL_FLAG_PUSH_MODAL | SWGUI_PANEL_FLAG_MODAL, TRUE);
            }
            break;
        }
        case GUIEVENT_Y_BUTTON:
            if (g_pAppManager->GetClientExoApp()->GetInGameGui()
                        ->m_LevelUpMode != 0 &&
                !g_pAppManager->GetClientExoApp()
                        ->GetCharacterChangeInProgress())
            {
                m_pManager->PlayGuiSound(CSWGuiManager::GUISOUND_CLICKED_DEFAULT);
                StartAutoLevelup();
            }
            break;
        case EVENT_NEXT_CHARACTER:
        {
            m_pManager->PlayGuiSound(CSWGuiManager::GUISOUND_ENTERED_DEFAULT);
            CServerInfo* pInfo =
                g_pAppManager->GetServerExoApp()->GetServerInfo();
            if (pInfo->m_bPartyPicking)
            {
                BOOL bFound = FALSE;
                int nNPC = m_nSelectedNPC + 1;
                while (nNPC < CSWPartyTable::MAX_NPCS)
                {
                    if (bFound)
                    {
                        break;
                    }
                    if (g_pAppManager->GetServerExoApp()->GetPartyTable()
                            ->GetIsNPCAvailable(nNPC))
                    {
                        CClientExoApp* pClient = g_pAppManager->GetClientExoApp();
                        OBJECT_ID oidNPC =
                            g_pAppManager->m_pServerExoApp->GetPartyTable()
                                ->GetNPCObject(nNPC, FALSE, TRUE);
                        if (pClient->GetCreatureByGameObjectID(
                                pClient->ServerToClientObjectId(oidNPC)) != NULL)
                        {
                            m_nSelectedNPC = nNPC;
                            bFound = TRUE;
                        }
                    }
                    nNPC++;
                }
                if (!bFound)
                {
                    m_nSelectedNPC = -1;
                }
            }
            else
            {
                g_pAppManager->GetClientExoApp()
                    ->ChangeCharacterToNextLivingPartyMember(FALSE, FALSE, 1);
            }
            UpdatePortraits();
            break;
        }
        case GUIEVENT_B_BUTTON:
        case GUIEVENT_START_BUTTON:
        case GUIEVENT_BACK_BUTTON:
        case GUIEVENT_EXIT:
            if (g_pAppManager->GetClientExoApp()->GetInGameGui()->HideSWInGameGui(
                    FALSE))
            {
#ifdef _XBOX
                g_pAppManager->GetClientExoApp()->SetInputClass(INPUT_CLASS_GAME);
#else
                g_pAppManager->GetClientExoApp()->SetInputClass(INPUT_CLASS_GAME, TRUE);
#endif
            }
            break;
        case GUIEVENT_RIGHT_STICK_LEFT:
            RotateCharacter(TRUE);
            break;
        case GUIEVENT_RIGHT_STICK_RIGHT:
            RotateCharacter(FALSE);
            break;
        }
    }
    return CSWGuiPanel::HandleInputEvent(nEvent, nState);
}
#endif
// PC 0x006AF970  Xbox 0x000E54B0
CSWGuiInGameCharacter::~CSWGuiInGameCharacter()
{
    delete m_pScriptSelect;
    delete m_pCreature;
}
// PC 0x006AFDA0  Xbox 0x000E5900
void CSWGuiInGameCharacter::SetStats()
{
    CClientExoApp* pClient = g_pAppManager->GetClientExoApp();
    m_nPartySize = pClient->GetSWParty()->GetNumCharacters();
    CSWCCreature* pCreature;
#ifdef _XBOX
    pCreature = pClient->GetSWParty()->GetCharacter(0);
#else
    if (!g_pAppManager->GetServerExoApp()->GetServerInfo()->m_bPartyPicking ||
        m_nSelectedNPC == -1)
    {
        pCreature = pClient->GetSWParty()->GetCharacter(0);
    }
    else
    {
        OBJECT_ID oidNPC =
            g_pAppManager->GetServerExoApp()->GetPartyTable()->GetNPCObject(
                m_nSelectedNPC, FALSE, TRUE);
        pCreature = pClient->GetCreatureByGameObjectID(
            pClient->ServerToClientObjectId(oidNPC));
    }
#endif
    CSWCCreatureStats* pStats = pCreature->m_pStats;
    CSWSCreature* pServerCreature = pCreature->GetServerCreature();
    CSWSCreatureStats* pServerStats = pServerCreature->m_pStats;
    unsigned char nClassIndex = pStats->GetNumClasses() - 1;
    unsigned char nClass = pStats->GetClass(nClassIndex);
    m_lblName.m_cText.m_cParams.SetText(pCreature->GetName());
    if (pStats->GetNumClasses() == 1)
    {
        unsigned char nFirstClass = pStats->GetClass(0);
        unsigned long nFirstClassNameStrRef = g_pRules->m_lstClasses[nFirstClass].m_nNameStrRef;
        m_lblClass1.m_cText.m_cParams.SetText(
            g_pAppManager->GetClientExoApp()->GetGUIString(
                nFirstClassNameStrRef));
        m_lblClass2.m_cText.m_cParams.SetText("");
        m_lblLevel1.m_cText.m_cParams.SetText(
            pStats->GetClassLevel(0));
        m_lblLevel2.m_cText.m_cParams.SetText("");
    }
    else
    {
        unsigned char nSecondClass = pStats->GetClass(1);
        unsigned long nSecondClassNameStrRef = g_pRules->m_lstClasses[nSecondClass].m_nNameStrRef;
        m_lblClass1.m_cText.m_cParams.SetText(
            g_pAppManager->GetClientExoApp()->GetGUIString(
                nSecondClassNameStrRef));
        unsigned char nFirstClass = pStats->GetClass(0);
        unsigned long nFirstClassNameStrRef = g_pRules->m_lstClasses[nFirstClass].m_nNameStrRef;
        m_lblClass2.m_cText.m_cParams.SetText(
            g_pAppManager->GetClientExoApp()->GetGUIString(
                nFirstClassNameStrRef));
        m_lblLevel1.m_cText.m_cParams.SetText(
            pStats->GetClassLevel(1));
        m_lblLevel2.m_cText.m_cParams.SetText(
            pStats->GetClassLevel(0));
    }
    CExoString sHitPoints;
    sHitPoints.Format("%d/%d", pStats->GetCurrentHitPoints(),
                      pStats->GetMaxHitPoints());
    m_lblVitalityStat.m_cText.m_cParams.SetText(sHitPoints);
    SetLabelBonusPenaltyColour(m_lblVitalityStat, pStats->m_nHitPointBonus);
    m_lblDefenseStat.m_cText.m_cParams.SetText(
        pStats->GetArmorClass(0));
    SetLabelBonusPenaltyColour(
        m_lblDefenseStat,
        pCreature->GetServerCreature()->GetTotalACEffectBonus());
    if (CSWClass::IsJedi(nClass))
    {
        short nForcePoints = pStats->m_nCurrentForcePoints;
        short nMaxForcePoints = pStats->m_nMaxForcePoints;
        nForcePoints += pStats->m_nForcePointBonus;
        sHitPoints.Format("%d/%d", nForcePoints, nMaxForcePoints);
        m_lblForceStat.m_cText.m_cParams.SetText(sHitPoints);
        m_lblForce.SetVisible(TRUE);
        m_lblForceStat.SetVisible(TRUE);
        SetLabelBonusPenaltyColour(m_lblForceStat,
                                   pStats->m_nForcePointBonus);
    }
    else
    {
        m_lblForce.SetVisible(FALSE);
        m_lblForceStat.SetVisible(FALSE);
    }
    int nBase = pServerStats->m_nStrengthBase;
    int nStat = pServerStats->GetSTRStat();
    m_lblStr.m_cText.m_cParams.SetText(nStat);
    SetModText(m_lblStrMod, pServerStats->GetSTRMod());
    SetLabelBonusPenaltyColour(m_lblStr, nStat - nBase);
    SetLabelBonusPenaltyColour(m_lblStrMod, nStat - nBase);
    nBase = pServerStats->m_nWisdomBase;
    nStat = pServerStats->GetWISStat();
    m_lblWis.m_cText.m_cParams.SetText(nStat);
    SetModText(m_lblWisMod, pServerStats->GetWISMod());
    SetLabelBonusPenaltyColour(m_lblWis, nStat - nBase);
    SetLabelBonusPenaltyColour(m_lblWisMod, nStat - nBase);
    nBase = pServerStats->m_nCharismaBase;
    nStat = pServerStats->GetCHAStat();
    m_lblCha.m_cText.m_cParams.SetText(nStat);
    SetModText(m_lblChaMod, pServerStats->GetCHAMod());
    SetLabelBonusPenaltyColour(m_lblCha, nStat - nBase);
    SetLabelBonusPenaltyColour(m_lblChaMod, nStat - nBase);
    nBase = pServerStats->m_nIntelligenceBase;
    nStat = pServerStats->GetINTStat();
    m_lblInt.m_cText.m_cParams.SetText(nStat);
    SetModText(m_lblIntMod, pServerStats->GetINTMod());
    SetLabelBonusPenaltyColour(m_lblInt, nStat - nBase);
    SetLabelBonusPenaltyColour(m_lblIntMod, nStat - nBase);
    nBase = pServerStats->m_nConstitutionBase;
    nStat = pServerStats->GetCONStat();
    m_lblCon.m_cText.m_cParams.SetText(nStat);
    SetModText(m_lblConMod, pServerStats->GetCONMod());
    SetLabelBonusPenaltyColour(m_lblCon, nStat - nBase);
    SetLabelBonusPenaltyColour(m_lblConMod, nStat - nBase);
    nBase = pServerStats->m_nDexterityBase;
    nStat = pServerStats->GetDEXStat();
    m_lblDex.m_cText.m_cParams.SetText(nStat);
    SetModText(m_lblDexMod, pServerStats->GetDEXMod(TRUE));
    SetLabelBonusPenaltyColour(m_lblDex, nStat - nBase);
    if (nStat == nBase)
    {
        SetLabelBonusPenaltyColour(
            m_lblDexMod, pServerStats->GetDEXMod(TRUE) - pServerStats->GetDEXMod());
    }
    else
    {
        SetLabelBonusPenaltyColour(m_lblDexMod, nStat - nBase);
    }
    int nCapped = 0;
    m_lblFortitudeStat.m_cText.m_cParams.SetText(
        pServerStats->GetFortSavingThrow());
    SetLabelBonusPenaltyColour(
        m_lblFortitudeStat, pCreature->GetServerCreature()->GetTotalEffectBonus(
                                CSWSCreature::EFFECT_BONUS_SAVING_THROW, NULL, nCapped, FALSE, FALSE,
                                CSWSCreature::SAVING_THROW_FORT, 0,
                                CSWSCreature::EFFECT_BONUS_FILTER_ALL,
                                CSWSCreature::EFFECT_BONUS_FILTER_ALL, FALSE));
    m_lblReflexStat.m_cText.m_cParams.SetText(
        pServerStats->GetReflexSavingThrow());
    SetLabelBonusPenaltyColour(
        m_lblReflexStat, pCreature->GetServerCreature()->GetTotalEffectBonus(
                             CSWSCreature::EFFECT_BONUS_SAVING_THROW, NULL, nCapped, FALSE, FALSE,
                             CSWSCreature::SAVING_THROW_REFLEX, 0,
                             CSWSCreature::EFFECT_BONUS_FILTER_ALL,
                             CSWSCreature::EFFECT_BONUS_FILTER_ALL, FALSE));
    m_lblWillStat.m_cText.m_cParams.SetText(
        pServerStats->GetWillSavingThrow());
    SetLabelBonusPenaltyColour(
        m_lblWillStat, pCreature->GetServerCreature()->GetTotalEffectBonus(
                           CSWSCreature::EFFECT_BONUS_SAVING_THROW, NULL, nCapped, FALSE, FALSE,
                           CSWSCreature::SAVING_THROW_WILL, 0,
                           CSWSCreature::EFFECT_BONUS_FILTER_ALL,
                           CSWSCreature::EFFECT_BONUS_FILTER_ALL, FALSE));
    m_lblExperienceStat.m_cText.m_cParams.SetText(
        pServerStats->GetExperience());
    m_lblNeededXP.m_cText.m_cParams.SetText(
        pServerStats->GetExpNeededForLevelUp());
    m_lblNeededXP.SetVisible(pServerStats->GetExpNeededForLevelUp() != -1);
    m_lblNextLevel.SetVisible(pServerStats->GetExpNeededForLevelUp() != -1);
#ifdef _XBOX
    BOOL bCanLevelUp = pServerStats->CanLevelUp();
    m_lblALevelUp.SetVisible(bCanLevelUp);
    m_lblA.SetVisible(bCanLevelUp);
    m_lblAuto.SetVisible(bCanLevelUp);
    m_lblY.SetVisible(bCanLevelUp);
#else
    BOOL bCanLevelUp = (m_nSelectedNPC == -1 ||
                      !g_pAppManager->GetServerExoApp()->GetServerInfo()->m_bPartyPicking) &&
                      pServerStats->CanLevelUp();
    m_btnLevelUp.SetVisible(bCanLevelUp);
    m_btnAuto.SetVisible(bCanLevelUp);
#endif
    int nIcon = 0;
    if (pServerCreature->GetEffectIconCount() > 0)
    {
        do
        {
            if (nIcon >= EFFECT_ICON_CAPACITY)
            {
                break;
            }
            const CResRef& sIcon =
                pServerCreature->m_lstEffectIcons[nIcon]->m_sIconResRef;
            m_lblGood[nIcon].m_cBorder.m_cParams.SetFillImage(sIcon, FALSE);
            m_lblGood[nIcon].SetShown(TRUE);
            nIcon++;
        } while (nIcon < pServerCreature->GetEffectIconCount());
    }
    m_lblMore.SetVisible(pServerCreature->GetEffectIconCount() > EFFECT_ICON_CAPACITY);
    while (nIcon < EFFECT_ICON_CAPACITY)
    {
        if (!m_lblGood[nIcon].m_bVisible)
        {
            break;
        }
        m_lblGood[nIcon].SetShown(FALSE);
        nIcon++;
    }
    if (m_pShownCreature != pCreature ||
        m_nShownAlignment != pServerStats->m_nAlignmentGoodEvil)
    {
        CCAppearanceInfo aAppearance = *pCreature->GetAppearance();
        aAppearance.m_oidHeadItem = OBJECT_INVALID;
        m_pCreature->SetPortrait(pCreature->GetPortrait(FALSE));
        if (g_bDo3DGUIs)
        {
            m_pCreature->SetAppearance(&aAppearance,
                CSWCCreature::APPEARANCE_PART_BODY | CSWCCreature::APPEARANCE_PART_HEAD, TRUE);
            short nAlignment = pCreature->m_pStats->m_nAlignmentGoodEvil;
            m_pCreature->GetAppearance()->SetAppearanceAlignment(nAlignment);
            CAurScene* pScene = m_viewCharacter.m_cScene.m_pScene;
            m_pCreature->AttachToScene(pScene);
            m_pCreature->SetPosition(Vector());
            m_pCreature->SetOrientation(Vector(1.0f, 0.0f, 0.0f));
            m_pCreature->Setup3DScene(m_viewCharacter, pCreature, NULL, TRUE);
        }
        m_pShownCreature = pCreature;
        m_nShownAlignment = pStats->m_nAlignmentGoodEvil;
        m_sldAlign.SetCurValue(ALIGNMENT_SLIDER_MAX - m_nShownAlignment);
    }
}
// PC 0x006B0B90  Xbox 0x000E66D0
void CSWGuiInGameCharacter::Draw(float fElapsed)
{
    SetStats();
    return CSWGuiPanel::Draw(fElapsed);
}
// PC 0x006B0BB0  Xbox 0x000E66F0
BOOL CSWGuiInGameCharacter::ShowLevelUpGUI(BOOL bAutomatic)
{
    BOOL bLevelUpMode = g_pAppManager->GetClientExoApp()->GetInGameGui()->m_LevelUpMode;
    if (bLevelUpMode &&
        !g_pAppManager->GetClientExoApp()->GetCharacterChangeInProgress())
    {
        SetStats();
        CSWGuiLevelUpCharGen* pLevelUp = new CSWGuiLevelUpCharGen(
            GetManager(),
            g_pAppManager->GetClientExoApp()->GetPlayerCreature()->GetObjectId(),
            m_pCreature);
        pLevelUp->m_pInGameCharacter = this;
        pLevelUp->m_nInputClass = bAutomatic ? INPUT_CLASS_GAME : INPUT_CLASS_GUI;
        m_pManager->AddPanel(pLevelUp, SWGUI_PANEL_FLAG_PUSH_MODAL | SWGUI_PANEL_FLAG_MODAL, TRUE);
        return TRUE;
    }
    return FALSE;
}
// PC 0x006B0CB0  Xbox 0x000E67D0
void CSWGuiInGameCharacter::StartAutoLevelup()
{
    CSWCCreature* pPlayer =
        g_pAppManager->GetClientExoApp()->GetSWParty()->GetPlayerCharacter();
    unsigned long nExperience = pPlayer->m_pStats->m_nExperience;
    unsigned char nLevel = pPlayer->m_pStats->GetLevel();
    unsigned char nNextLevel = nLevel + 1;
    CExoString sMessage;
#ifdef _XBOX
    for (;;)
    {
        EXOXBOXASSERT(nNextLevel >= 0);
        if (nExperience < g_pRules->m_anExperience[nNextLevel])
        {
            break;
        }
        nNextLevel++;
    }
#else
    while (nExperience >= g_pRules->m_anExperience[nNextLevel])
    {
        nNextLevel++;
    }
#endif
    g_pTlkTable->SetCustomToken(0, nLevel);
    g_pTlkTable->SetCustomToken(1, nNextLevel);
    sMessage = g_pTlkTable->GetSimpleString(0x8FCB);
    g_pTlkTable->ParseStr(sMessage);
    CSWGuiMessageBox* pMessageBox =
        g_pAppManager->GetClientExoApp()->GetInGameGui()->m_pMessageBox;
    pMessageBox->SetAllowCancel(TRUE);
    pMessageBox->SetMessage(sMessage);
    pMessageBox->SetCallback(
        this, static_cast<CSWGuiHandler>(&CSWGuiInGameCharacter::DoAutoLevelup),
        NULL);
    m_pManager->AddPanel(pMessageBox, SWGUI_PANEL_FLAG_PUSH_MODAL, TRUE);
}
// PC 0x006AEAC0  Xbox 0x000E5160
void CSWGuiBlackenedLabel::Draw(float fElapsed)
{
    CSWGuiExtent cExtent = m_cText.m_cExtent;
    Vector vColor = m_cText.m_cParams.m_vColor;
    m_cText.m_cParams.SetColor(CGuiInGame::COLOR_BLACK);
    cExtent.m_nLeft--;
    cExtent.m_nTop++;
    m_cText.SetExtent(cExtent);
    m_cText.Draw(fElapsed);
    cExtent.m_nLeft += 2;
    m_cText.SetExtent(cExtent);
    m_cText.Draw(fElapsed);
    cExtent.m_nTop -= 2;
    m_cText.SetExtent(cExtent);
    m_cText.Draw(fElapsed);
    cExtent.m_nLeft -= 2;
    m_cText.SetExtent(cExtent);
    m_cText.Draw(fElapsed);
    m_cText.m_cParams.SetColor(vColor);
    cExtent.m_nTop++;
    cExtent.m_nLeft++;
    m_cText.SetExtent(cExtent);
    CSWGuiLabel::Draw(fElapsed);
}
// PC 0x006AEBF0  Xbox 0x000E52A0
void CSWGuiInGameCharacter::AttachModel()
{
    if (g_bDo3DGUIs)
    {
        m_pCreature->AttachToScene(m_viewCharacter.m_cScene.m_pScene);
        CAurBehaviorAttachTranslate* pNode =
            (CAurBehaviorAttachTranslate*)m_viewCharacter.m_cScene.m_pCamera->GetBehavior(CAurBehavior::TYPE_ATTACH_TRANSLATE);
        if (pNode != NULL)
        {
            pNode->m_nWorldSpace = 1;
            pNode->m_vTranslation =
                Vector(0.0f, 0.0f, m_pCreature->GetHeadHeightOffset());
        }
    }
}
// PC 0x006AEC80  Xbox 0x000E5330
void CSWGuiInGameCharacter::DoAutoLevelup(CSWGuiControl* pControl)
{
    CGuiInGame* pInGame = g_pAppManager->GetClientExoApp()->GetInGameGui();
    if (pInGame->m_pMessageBox->m_bAccepted)
    {
        CSWCCreature* pPlayer =
            g_pAppManager->GetClientExoApp()->GetSWParty()->GetPlayerCharacter();
        CSWSCreature* pServerCreature = pPlayer->GetServerCreature();
        if (pServerCreature != NULL)
        {
            pServerCreature->m_pStats->AutoLevelup(FALSE);
        }
    }
}
// PC 0x006AECD0  Xbox 0x000E5380
void CSWGuiInGameCharacter::SetLabelBonusPenaltyColour(CSWGuiLabel& lblStat,
                                                       int nBonus)
{
    if (nBonus > 0)
    {
        lblStat.m_cText.m_cParams.SetColor(CGuiInGame::COLOR_GREEN);
    }
    else if (nBonus < 0)
    {
        lblStat.m_cText.m_cParams.SetColor(CGuiInGame::COLOR_RED);
    }
    else
    {
        lblStat.m_cText.m_cParams.SetColor(CGuiInGame::COLOR_BLUE);
    }
}
// PC 0x006AED20  Xbox 0x000E53D0
void CSWGuiInGameCharacter::RotateCharacter(BOOL bLeft)
{
    float fYaw = bLeft ? -10.0f : 10.0f;
    m_pCreature->SetOrientation(
        YawPitchRoll(fYaw, 0.0f, 0.0f) * m_pCreature->m_vOrientation);
}

#ifndef _XBOX
void CSWGuiInGameCharacter::RotateCharacterLeft(int nControl)  // PC 0x006AED90
{
    m_pCreature->SetOrientation(
        YawPitchRoll(-10.0f, 0.0f, 0.0f) * m_pCreature->m_vOrientation);
}
// PC 0x006AEDE0
void CSWGuiInGameCharacter::RotateCharacterRight(int nControl)
{
    m_pCreature->SetOrientation(
        YawPitchRoll(10.0f, 0.0f, 0.0f) * m_pCreature->m_vOrientation);
}
// PC 0x006AEE30
void CSWGuiInGameCharacter::UpdatePortraits()
{
    CSWServerInfo* pInfo =
        (CSWServerInfo*)g_pAppManager->GetServerExoApp()->GetServerInfo();
    if (pInfo->m_bPartyPicking)
    {
        BOOL bSecond = FALSE;
        BOOL bFirst = FALSE;
        int nIndex = m_btnChange1.m_nIndex;
        char nStart = nIndex;
        if ((char)nIndex == CHARACTER_INDEX_NONE)
        {
            nStart = m_nSelectedNPC + 1;
        }
        int nNPC;
        for (nNPC = nStart; nNPC < CSWPartyTable::MAX_NPCS; nNPC++)
        {
            if (bSecond)
            {
                break;
            }
            if (nNPC != m_nSelectedNPC)
            {
                if (g_pAppManager->GetServerExoApp()->GetPartyTable()
                        ->GetIsNPCAvailable(nNPC))
                {
                    CClientExoApp* pClient = g_pAppManager->GetClientExoApp();
                    OBJECT_ID oidNPC =
                        g_pAppManager->m_pServerExoApp->GetPartyTable()
                            ->GetNPCObject(nNPC, FALSE, TRUE);
                    CSWCCreature* pCreature =
                        pClient->GetCreatureByGameObjectID(
                            pClient->ServerToClientObjectId(oidNPC));
                    if (pCreature != NULL)
                    {
                        if (bFirst)
                        {
                            {
                                CResRef* pPortrait = &pCreature->GetPortrait(TRUE);
                                m_btnChange2.m_cBorder.m_cParams.SetFillImage(
                                    *pPortrait, FALSE);
                            }
                            {
                                CResRef* pPortrait = &pCreature->GetPortrait(TRUE);
                                m_btnChange2.m_cHilite.m_cParams.SetFillImage(
                                    *pPortrait, FALSE);
                            }
                            m_btnChange2.m_nIndex = nNPC;
                            bSecond = TRUE;
                        }
                        else
                        {
                            {
                                CResRef* pPortrait = &pCreature->GetPortrait(TRUE);
                                m_btnChange1.m_cBorder.m_cParams.SetFillImage(
                                    *pPortrait, FALSE);
                            }
                            {
                                CResRef* pPortrait = &pCreature->GetPortrait(TRUE);
                                m_btnChange1.m_cHilite.m_cParams.SetFillImage(
                                    *pPortrait, FALSE);
                            }
                            m_btnChange1.m_nIndex = nNPC;
                            bFirst = TRUE;
                        }
                    }
                }
            }
        }
        if (m_nSelectedNPC != CHARACTER_INDEX_PLAYER && !bSecond)
        {
            if (!bFirst)
            {
                {
                    CResRef* pPortrait =
                        &g_pAppManager->m_pClientExoApp->GetPlayerCreature()
                             ->GetPortrait(TRUE);
                    m_btnChange1.m_cBorder.m_cParams.SetFillImage(*pPortrait, FALSE);
                }
                {
                    CResRef* pPortrait =
                        &g_pAppManager->m_pClientExoApp->GetPlayerCreature()
                             ->GetPortrait(TRUE);
                    m_btnChange1.m_cHilite.m_cParams.SetFillImage(*pPortrait, FALSE);
                }
                m_btnChange1.m_nIndex = CHARACTER_INDEX_PLAYER;
                bFirst = TRUE;
            }
            else
            {
                {
                    CResRef* pPortrait =
                        &g_pAppManager->m_pClientExoApp->GetPlayerCreature()
                             ->GetPortrait(TRUE);
                    m_btnChange2.m_cBorder.m_cParams.SetFillImage(*pPortrait, FALSE);
                }
                {
                    CResRef* pPortrait =
                        &g_pAppManager->m_pClientExoApp->GetPlayerCreature()
                             ->GetPortrait(TRUE);
                    m_btnChange2.m_cHilite.m_cParams.SetFillImage(*pPortrait, FALSE);
                }
                m_btnChange2.m_nIndex = CHARACTER_INDEX_PLAYER;
                bSecond = TRUE;
            }
        }
        if (!bSecond)
        {
            for (int nLow = 0; nLow < nStart; nLow++)
            {
                if (bSecond)
                {
                    break;
                }
                if (nLow != m_nSelectedNPC)
                {
                    if (g_pAppManager->GetServerExoApp()->GetPartyTable()
                            ->GetIsNPCAvailable(nLow))
                    {
                        CClientExoApp* pClient = g_pAppManager->GetClientExoApp();
                        OBJECT_ID oidNPC =
                            g_pAppManager->m_pServerExoApp->GetPartyTable()
                                ->GetNPCObject(nLow, FALSE, TRUE);
                        CSWCCreature* pCreature =
                            pClient->GetCreatureByGameObjectID(
                                pClient->ServerToClientObjectId(oidNPC));
                        if (pCreature != NULL)
                        {
                            if (bFirst)
                            {
                                {
                                    CResRef* pPortrait = &pCreature->GetPortrait(TRUE);
                                    m_btnChange2.m_cBorder.m_cParams.SetFillImage(
                                        *pPortrait, FALSE);
                                }
                                {
                                    CResRef* pPortrait = &pCreature->GetPortrait(TRUE);
                                    m_btnChange2.m_cHilite.m_cParams.SetFillImage(
                                        *pPortrait, FALSE);
                                }
                                m_btnChange2.m_nIndex = nLow;
                                bSecond = TRUE;
                            }
                            else
                            {
                                {
                                    CResRef* pPortrait = &pCreature->GetPortrait(TRUE);
                                    m_btnChange1.m_cBorder.m_cParams.SetFillImage(
                                        *pPortrait, FALSE);
                                }
                                {
                                    CResRef* pPortrait = &pCreature->GetPortrait(TRUE);
                                    m_btnChange1.m_cHilite.m_cParams.SetFillImage(
                                        *pPortrait, FALSE);
                                }
                                m_btnChange1.m_nIndex = nLow;
                                bFirst = TRUE;
                            }
                        }
                    }
                }
            }
        }
        m_btnChange1.SetVisible(bFirst);
        m_btnChange2.SetVisible(bSecond);
        m_btnCharLeft.SetVisible(
            g_pAppManager->GetServerExoApp()->GetPartyTable()
                ->GetNumNPCAvailable() > 2);
        m_btnCharRight.SetVisible(
            g_pAppManager->GetServerExoApp()->GetPartyTable()
                ->GetNumNPCAvailable() > 2);
    }
    else
    {
        CSWParty* pParty = g_pAppManager->GetClientExoApp()->GetSWParty();
        if (pParty->m_nCharacters > 1)
        {
            m_btnChange1.SetVisible(TRUE);
            {
                CResRef* pPortrait = &pParty->GetCharacter(1)->GetPortrait(TRUE);
                m_btnChange1.m_cBorder.m_cParams.SetFillImage(
                    *pPortrait, FALSE);
            }
            {
                CResRef* pPortrait = &pParty->GetCharacter(1)->GetPortrait(TRUE);
                m_btnChange1.m_cHilite.m_cParams.SetFillImage(
                    *pPortrait, FALSE);
            }
        }
        else
        {
            m_btnChange1.SetVisible(FALSE);
        }
        if (pParty->m_nCharacters > 2)
        {
            m_btnChange2.SetVisible(TRUE);
            {
                CResRef* pPortrait = &pParty->GetCharacter(2)->GetPortrait(TRUE);
                m_btnChange2.m_cBorder.m_cParams.SetFillImage(
                    *pPortrait, FALSE);
            }
            {
                CResRef* pPortrait = &pParty->GetCharacter(2)->GetPortrait(TRUE);
                m_btnChange2.m_cHilite.m_cParams.SetFillImage(
                    *pPortrait, FALSE);
            }
        }
        else
        {
            m_btnChange2.SetVisible(FALSE);
        }
    }
}
// PC 0x006AF350
void CSWGuiInGameCharacter::OnChangeCharacter(CSWGuiControl* pControl)
{
    int nMember = 1;
    if (pControl->m_bSelected)
    {
        CSWServerInfo* pInfo =
            (CSWServerInfo*)g_pAppManager->GetServerExoApp()->GetServerInfo();
        if (pInfo->m_bPartyPicking)
        {
            char nNPC = pControl->m_nIndex;
            CSWCCreature* pCreature;
            if (nNPC == CHARACTER_INDEX_PLAYER)
            {
                pCreature = g_pAppManager->GetClientExoApp()->GetPlayerCreature();
            }
            else
            {
                CClientExoApp* pClient = g_pAppManager->GetClientExoApp();
                OBJECT_ID oidNPC =
                    g_pAppManager->m_pServerExoApp->GetPartyTable()
                        ->GetNPCObject(nNPC, FALSE, TRUE);
                pCreature = pClient->GetCreatureByGameObjectID(
                    pClient->ServerToClientObjectId(oidNPC));
            }
            if (pCreature != NULL)
            {
                if (m_btnCharRight.m_bVisible)
                {
                    if (pControl == &m_btnChange1)
                    {
                        m_btnChange1.m_nIndex = m_btnChange2.m_nIndex;
                    }
                }
                else
                {
                    m_btnChange1.m_nIndex = CHARACTER_INDEX_NONE;
                }
                m_nSelectedNPC = nNPC;
            }
        }
        else
        {
            if (pControl == &m_btnChange2)
            {
                nMember = 2;
            }
            if (!g_pAppManager->GetClientExoApp()
                    ->ChangeCharacterToNextLivingPartyMember(FALSE, FALSE, nMember))
            {
                return;
            }
            m_pManager->PlayGuiSound(CSWGuiManager::GUISOUND_ENTERED_DEFAULT);
        }
        m_pManager->PlayGuiSound(CSWGuiManager::GUISOUND_ENTERED_DEFAULT);
        UpdatePortraits();
    }
}
// PC 0x006AF450
void CSWGuiInGameCharacter::OnSwitchLeft(CSWGuiControl* pControl)
{
    if (pControl->m_bSelected)
    {
        char nFirst = m_btnChange1.m_nIndex;
        BOOL bFound = FALSE;
        if (nFirst != CHARACTER_INDEX_NONE)
        {
            m_btnChange2.m_cBorder.m_cParams.SetFillImage(
                m_btnChange1.m_cBorder.m_cParams.m_cFillImage, FALSE);
            m_btnChange2.m_cHilite.m_cParams.SetFillImage(
                m_btnChange1.m_cHilite.m_cParams.m_cFillImage, FALSE);
            m_btnChange2.m_nIndex = m_btnChange1.m_nIndex;
            int nNPC = nFirst - 1;
            while (nNPC >= 0 && !bFound)
            {
                if (nNPC != m_nSelectedNPC)
                {
                    if (g_pAppManager->GetServerExoApp()->GetPartyTable()
                            ->GetIsNPCAvailable(nNPC))
                    {
                        CClientExoApp* pClient = g_pAppManager->GetClientExoApp();
                        OBJECT_ID oidNPC =
                            g_pAppManager->m_pServerExoApp->GetPartyTable()
                                ->GetNPCObject(nNPC, FALSE, TRUE);
                        CSWCCreature* pCreature =
                            pClient->GetCreatureByGameObjectID(
                                pClient->ServerToClientObjectId(oidNPC));
                        if (pCreature != NULL)
                        {
                            {
                                CResRef* pPortrait = &pCreature->GetPortrait(TRUE);
                                m_btnChange1.m_cBorder.m_cParams.SetFillImage(
                                    *pPortrait, FALSE);
                            }
                            {
                                CResRef* pPortrait = &pCreature->GetPortrait(TRUE);
                                m_btnChange1.m_cHilite.m_cParams.SetFillImage(
                                    *pPortrait, FALSE);
                            }
                            m_btnChange1.m_nIndex = nNPC;
                            bFound = TRUE;
                        }
                    }
                }
                nNPC--;
            }
            if (!bFound)
            {
                if (m_nSelectedNPC == CHARACTER_INDEX_PLAYER ||
                    (char)m_btnChange2.m_nIndex == CHARACTER_INDEX_PLAYER)
                {
                    for (int nHigh = CSWPartyTable::MAX_NPCS - 1; nHigh > nFirst && !bFound; nHigh--)
                    {
                        if (nHigh != m_nSelectedNPC)
                        {
                            if (g_pAppManager->GetServerExoApp()->GetPartyTable()
                                    ->GetIsNPCAvailable(nHigh))
                            {
                                CClientExoApp* pClient =
                                    g_pAppManager->GetClientExoApp();
                                OBJECT_ID oidNPC =
                                    g_pAppManager->m_pServerExoApp
                                        ->GetPartyTable()
                                        ->GetNPCObject(nHigh, FALSE, TRUE);
                                CSWCCreature* pCreature =
                                    pClient->GetCreatureByGameObjectID(
                                        pClient->ServerToClientObjectId(
                                            oidNPC));
                                if (pCreature != NULL)
                                {
                                    {
                                        CResRef* pPortrait = &pCreature->GetPortrait(TRUE);
                                        m_btnChange1.m_cBorder.m_cParams.SetFillImage(
                                            *pPortrait, FALSE);
                                    }
                                    {
                                        CResRef* pPortrait = &pCreature->GetPortrait(TRUE);
                                        m_btnChange1.m_cHilite.m_cParams.SetFillImage(
                                            *pPortrait, FALSE);
                                    }
                                    m_btnChange1.m_nIndex = nHigh;
                                    bFound = TRUE;
                                }
                            }
                        }
                    }
                }
                else
                {
                    {
                        CResRef* pPortrait = &g_pAppManager->m_pClientExoApp->GetPlayerCreature()->GetPortrait(TRUE);
                        m_btnChange1.m_cBorder.m_cParams.SetFillImage(
                            *pPortrait, FALSE);
                    }
                    {
                        CResRef* pPortrait = &g_pAppManager->m_pClientExoApp->GetPlayerCreature()->GetPortrait(TRUE);
                        m_btnChange1.m_cHilite.m_cParams.SetFillImage(
                            *pPortrait, FALSE);
                    }
                    m_btnChange1.m_nIndex = CHARACTER_INDEX_PLAYER;
                }
            }
        }
    }
}
// PC 0x006AF6D0
void CSWGuiInGameCharacter::OnSwitchRight(CSWGuiControl* pControl)
{
    if (pControl->m_bSelected)
    {
        char nSecond = m_btnChange2.m_nIndex;
        BOOL bFound = FALSE;
        if (nSecond != CHARACTER_INDEX_NONE)
        {
            m_btnChange1.m_cBorder.m_cParams.SetFillImage(
                m_btnChange2.m_cBorder.m_cParams.m_cFillImage, FALSE);
            m_btnChange1.m_cHilite.m_cParams.SetFillImage(
                m_btnChange2.m_cHilite.m_cParams.m_cFillImage, FALSE);
            m_btnChange1.m_nIndex = m_btnChange2.m_nIndex;
            int nNPC = nSecond + 1;
            while (nNPC < CSWPartyTable::MAX_NPCS && !bFound)
            {
                if (nNPC != m_nSelectedNPC)
                {
                    if (g_pAppManager->GetServerExoApp()->GetPartyTable()
                            ->GetIsNPCAvailable(nNPC))
                    {
                        CClientExoApp* pClient = g_pAppManager->GetClientExoApp();
                        OBJECT_ID oidNPC =
                            g_pAppManager->m_pServerExoApp->GetPartyTable()
                                ->GetNPCObject(nNPC, FALSE, TRUE);
                        CSWCCreature* pCreature =
                            pClient->GetCreatureByGameObjectID(
                                pClient->ServerToClientObjectId(oidNPC));
                        if (pCreature != NULL)
                        {
                            {
                                CResRef* pPortrait = &pCreature->GetPortrait(TRUE);
                                m_btnChange2.m_cBorder.m_cParams.SetFillImage(
                                    *pPortrait, FALSE);
                            }
                            {
                                CResRef* pPortrait = &pCreature->GetPortrait(TRUE);
                                m_btnChange2.m_cHilite.m_cParams.SetFillImage(
                                    *pPortrait, FALSE);
                            }
                            m_btnChange2.m_nIndex = nNPC;
                            bFound = TRUE;
                        }
                    }
                }
                nNPC++;
            }
            if (!bFound)
            {
                if (m_nSelectedNPC != CHARACTER_INDEX_PLAYER)
                {
                    {
                        CResRef* pPortrait = &g_pAppManager->m_pClientExoApp->GetPlayerCreature() ->GetPortrait(TRUE);
                        m_btnChange2.m_cBorder.m_cParams.SetFillImage(
                            *pPortrait, FALSE);
                    }
                    {
                        CResRef* pPortrait = &g_pAppManager->m_pClientExoApp->GetPlayerCreature() ->GetPortrait(TRUE);
                        m_btnChange2.m_cHilite.m_cParams.SetFillImage(
                            *pPortrait, FALSE);
                    }
                    m_btnChange2.m_nIndex = CHARACTER_INDEX_PLAYER;
                }
                else
                {
                    for (int nLow = 0; nLow < nSecond && !bFound; nLow++)
                    {
                        if (nLow != m_nSelectedNPC)
                        {
                            if (g_pAppManager->GetServerExoApp()->GetPartyTable()
                                    ->GetIsNPCAvailable(nLow))
                            {
                                CClientExoApp* pClient =
                                    g_pAppManager->GetClientExoApp();
                                OBJECT_ID oidNPC =
                                    g_pAppManager->m_pServerExoApp
                                        ->GetPartyTable()
                                        ->GetNPCObject(nLow, FALSE, TRUE);
                                CSWCCreature* pCreature =
                                    pClient->GetCreatureByGameObjectID(
                                        pClient->ServerToClientObjectId(
                                            oidNPC));
                                if (pCreature != NULL)
                                {
                                    {
                                        CResRef* pPortrait = &pCreature->GetPortrait(TRUE);
                                        m_btnChange2.m_cBorder.m_cParams.SetFillImage(
                                            *pPortrait, FALSE);
                                    }
                                    {
                                        CResRef* pPortrait = &pCreature->GetPortrait(TRUE);
                                        m_btnChange2.m_cHilite.m_cParams.SetFillImage(
                                            *pPortrait, FALSE);
                                    }
                                    m_btnChange2.m_nIndex = nLow;
                                    bFound = TRUE;
                                }
                            }
                        }
                    }
                }

            }
        }
    }
}
#endif

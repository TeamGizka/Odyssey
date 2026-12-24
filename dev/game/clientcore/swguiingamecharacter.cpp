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
#include "nwseffectlist.h"
// PC 0x0071B060 GOG 0x0071AD60 Xbox 0x000F5850
inline void CSWGuiInGameCharacter::SetModText(CSWGuiLabel& lblMod, int nMod)
{
    lblMod.m_cText.m_cParams.SetText(nMod > 0 ? CExoString("+") + nMod
                                              : CExoString(nMod));
}
// PC 0x0071CA10 GOG 0x0071B960 Xbox 0x000F7430
CSWGuiInGameCharacter::CSWGuiInGameCharacter(CSWGuiManager* pManager)
    : CSWGuiPanel(pManager)
{
#ifdef _XBOX
    StartLoadFromLayout("character_x");
#else
    StartLoadFromLayout("character_p");
#endif
    InitControl(m_lblForceMastery, "LBL_FORCEMASTERY", TRUE);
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
    InitControl(m_viewCharacter, "LBL_3DCHAR", TRUE);
    InitControl(m_lblBevel, "LBL_BEVEL", TRUE);
    InitControl(m_lblBevel2, "LBL_BEVEL2", TRUE);
    InitControl(m_sldAlign, "SLD_ALIGN", TRUE);
    InitControl(m_lblLight, "LBL_LIGHT", TRUE);
    InitControl(m_lblDark, "LBL_DARK", TRUE);
    InitControl(m_lblALevelUp, "LBL_A_LEVEL_UP", TRUE);
    InitControl(m_lblA, "LBL_A", TRUE);
    InitControl(m_lblAuto, "LBL_AUTO", TRUE);
    InitControl(m_lblY, "LBL_Y", TRUE);
    InitControl(m_lblExit, "LBL_EXIT", TRUE);
    InitControl(m_lblStart, "LBL_START", TRUE);
    InitControl(m_lblBlack, "LBL_BLACK", TRUE);
    InitControl(m_lblChangeChar, "LBL_CHANGECHAR", TRUE);
    InitControl(m_lblTitle, "LBL_TITLE", TRUE);
    InitControl(m_alblBar[0], "LBL_BAR1", TRUE);
    InitControl(m_alblBar[1], "LBL_BAR2", TRUE);
    InitControl(m_alblBar[2], "LBL_BAR3", TRUE);
    InitControl(m_alblBar[3], "LBL_BAR4", TRUE);
    InitControl(m_alblBar[4], "LBL_BAR5", TRUE);
    InitControl(m_alblBar[5], "LBL_BAR6", TRUE);
    InitControl(m_alblBar[6], "LBL_BAR7", TRUE);
    InitControl(m_lblStatBack, "LBL_STATBACK", TRUE);
    InitControl(m_lblStatBorder, "LBL_STATBORD", TRUE);
    InitControl(m_lblExpBack, "LBL_EXPBACK", TRUE);
    StopLoadFromLayout();
    m_vStatColor = m_lblVitalityStat.m_cText.m_cParams.m_vColor;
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
    m_lblForceMastery.SetShown(FALSE);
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
    InitControl(m_btnExit, "BTN_EXIT", TRUE);
    InitControl(m_btn3DChar, "BTN_3DCHAR", TRUE);
    InitControl(m_alblBar[0], "LBL_BAR1", TRUE);
    InitControl(m_alblBar[1], "LBL_BAR2", TRUE);
    InitControl(m_alblBar[2], "LBL_BAR3", TRUE);
    InitControl(m_alblBar[3], "LBL_BAR4", TRUE);
    InitControl(m_alblBar[4], "LBL_BAR5", TRUE);
    InitControl(m_alblBar[5], "LBL_BAR6", TRUE);
    InitControl(m_lblXpBack, "LBL_XP_BACK", TRUE);
    InitControl(m_lblMoreBack, "LBL_MORE_BACK", TRUE);
    InitControl(m_lblTitle, "LBL_TITLE", TRUE);
    InitControl(m_lblStatsBorder, "LBL_STATSBORDER", TRUE);
    StopLoadFromLayout();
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
    m_lblForceMastery.SetShown(FALSE);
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
    m_btnExit.SetFocusable(FALSE);
    m_btnExit.AddEvent(
        GUIEVENT_A_BUTTON, this,
        reinterpret_cast<CSWGuiHandler>(&CSWGuiPanel::OnBButtonPressed));
    m_sldAlign.SetFocusable(FALSE);
#endif
}
// PC 0x0071DC60 GOG 0x0071D950 Xbox 0x000F8980
void CSWGuiInGameCharacter::OnPanelAdded()
{
#ifdef _XBOX
    SetStats();
    m_lblBlack.SetVisible(
        g_pAppManager->GetClientExoApp()->GetSWParty()->GetNumCharacters() > 1);
    m_lblChangeChar.SetVisible(
        g_pAppManager->GetClientExoApp()->GetSWParty()->GetNumCharacters() > 1);
#else
    SetStats();
#endif
#ifndef _XBOX
    CSWGuiPanel::OnPanelAdded();
#endif
}

void CSWGuiInGameCharacter::HandleInputEvent(int nEvent, int nState)  // PC 0x0071DC70 GOG 0x0071D960 Xbox 0x000F89F0
{
    g_pAppManager->GetClientExoApp()->GetSWParty()->GetCharacter(0);
    if (nState != 0)
    {
        CClientExoApp* pClient = g_pAppManager->GetClientExoApp();
        switch (nEvent)
        {
        case GUIEVENT_A_BUTTON:
            if (pClient->GetInGameGui()
                        ->m_LevelUpMode != 0 &&
                !g_pAppManager->GetClientExoApp()
                        ->GetCharacterChangeInProgress())
            {
                m_pManager->PlayGuiSound(CSWGuiManager::GUISOUND_CLICKED_DEFAULT);
                ShowLevelUpGUI(FALSE);
            }
            break;
        case GUIEVENT_Y_BUTTON:
            if (pClient->GetInGameGui()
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
#ifdef _XBOX
            pClient->ChangeCharacterToNextLivingPartyMember(FALSE, FALSE);
#else
            pClient->ChangeCharacterToNextLivingPartyMember(FALSE, FALSE, 1);
#endif
            break;
        }
        case GUIEVENT_B_BUTTON:
        case GUIEVENT_START_BUTTON:
        case GUIEVENT_BACK_BUTTON:
#ifdef _XBOX
            if (pClient->GetInGameGui()->HideSWInGameGui())
#else
        case GUIEVENT_EXIT:
            if (pClient->GetInGameGui()->HideSWInGameGui(
                    FALSE))
#endif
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
// PC 0x0071B8C0 GOG 0x0071AFF0 Xbox 0x000F5DD0
CSWGuiInGameCharacter::~CSWGuiInGameCharacter()
{
    delete m_pCreature;
}
// PC 0x0071BC70 GOG 0x0071CBB0 Xbox 0x000F68E0
void CSWGuiInGameCharacter::SetStats()
{
    CClientExoApp* pClient = g_pAppManager->GetClientExoApp();
    m_nPartySize = pClient->GetSWParty()->GetNumCharacters();
    CSWCCreature* pCreature;
#ifdef _XBOX
    pCreature = pClient->GetSWParty()->GetCharacter(0);
#else
    pCreature = pClient->GetSWParty()->GetCharacter(0);
#endif
    CSWCCreatureStats* pStats = pCreature->m_pStats;
    CSWSCreature* pServerCreature = pCreature->GetServerCreature();
    CSWSCreatureStats* pServerStats = pServerCreature->m_pStats;
    unsigned char nClassIndex = pStats->GetNumClasses() - 1;
    unsigned char nClass = pStats->GetClass(nClassIndex);
    CExoString sHitPoints;
    sHitPoints.Format("%d/%d", pStats->GetCurrentHitPoints(),
                      pStats->GetMaxHitPoints());
    m_lblVitalityStat.m_cText.m_cParams.SetText(sHitPoints);
    SetLabelBonusPenaltyColour(m_lblVitalityStat, pStats->m_nHitPointBonus);
    m_lblDefenseStat.m_cText.m_cParams.SetText(
        pStats->GetArmorClass(1));
    m_lblDefenseStat.m_cText.m_cParams.SetColor(CGuiInGame::COLOR_NEW_TEXT);
    if (CSWClass::IsJedi(nClass))
    {
        int nForcePoints = pStats->GetForcePoints();
        int nMaxForcePoints = pStats->GetMaxForcePoints();
        if (nMaxForcePoints < 1)
        {
            nForcePoints = 0;
        }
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
    int nDexBase = pServerStats->m_nDexterityBase;
    unsigned char nDexStat = pServerStats->GetDEXStat();
    m_lblDex.m_cText.m_cParams.SetText(nDexStat);
    SetModText(m_lblDexMod, pServerStats->GetDEXMod(TRUE));
    SetLabelBonusPenaltyColour(m_lblDex, nDexStat - nDexBase);
    if (nDexStat == nDexBase)
    {
        SetLabelBonusPenaltyColour(
            m_lblDexMod, pServerStats->GetDEXMod(TRUE) - pServerStats->GetDEXMod());
    }
    else
    {
        SetLabelBonusPenaltyColour(m_lblDexMod, nDexStat - nDexBase);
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
    m_alblBar[6].SetVisible(bCanLevelUp);
    m_lblAuto.SetVisible(bCanLevelUp);
    m_lblY.SetVisible(bCanLevelUp);
#else
    BOOL bCanLevelUp = pServerStats->CanLevelUp();
    m_btnLevelUp.SetVisible(bCanLevelUp);
    m_btnAuto.SetVisible(bCanLevelUp);
#endif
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
#ifdef _XBOX
            short nAlignment = pCreature->m_pStats->m_nAlignmentGoodEvil;
#else
            int nAlignment = pCreature->GetStats()->m_nAlignmentGoodEvil;
#endif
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
        unsigned long nMasteryStrRef;
        if (pServerCreature->HasEffect(CSWSEffectListHandler::EFFECT_PUREGOODPOWERS))
        {
            switch (nClass)
            {
            case CSWClass::CLASS_INDEX_JEDIGUARDIAN:
            case CSWClass::CLASS_INDEX_JEDIWEAPONMASTER:
            case CSWClass::CLASS_INDEX_SITHMARAUDER:
                nMasteryStrRef = STRREF_LIGHT_MASTERY_STR;
                break;
            case CSWClass::CLASS_INDEX_JEDISENTINEL:
            case CSWClass::CLASS_INDEX_JEDIWATCHMAN:
            case CSWClass::CLASS_INDEX_SITHASSASSIN:
                nMasteryStrRef = STRREF_LIGHT_MASTERY_CON;
                break;
            case CSWClass::CLASS_INDEX_JEDICONSULAR:
            case CSWClass::CLASS_INDEX_JEDIMASTER:
            case CSWClass::CLASS_INDEX_SITHLORD:
                nMasteryStrRef = STRREF_LIGHT_MASTERY_WIS;
                break;
            default:
                m_lblForceMastery.SetVisible(FALSE);
#ifdef _XBOX
                goto MasteryDone;
#else
                return;
#endif
            }
            m_lblForceMastery.SetVisible(TRUE);
            m_lblForceMastery.m_cText.m_cParams.SetStrRef(nMasteryStrRef);
        }
        else if (pServerCreature->HasEffect(CSWSEffectListHandler::EFFECT_PUREEVILPOWERS))
        {
            switch (nClass)
            {
            case CSWClass::CLASS_INDEX_JEDIGUARDIAN:
            case CSWClass::CLASS_INDEX_JEDIWEAPONMASTER:
            case CSWClass::CLASS_INDEX_SITHMARAUDER:
                nMasteryStrRef = STRREF_DARK_MASTERY_DAMAGE;
                break;
            case CSWClass::CLASS_INDEX_JEDISENTINEL:
            case CSWClass::CLASS_INDEX_JEDIWATCHMAN:
            case CSWClass::CLASS_INDEX_SITHASSASSIN:
                nMasteryStrRef = STRREF_DARK_MASTERY_DEX;
                break;
            case CSWClass::CLASS_INDEX_JEDICONSULAR:
            case CSWClass::CLASS_INDEX_JEDIMASTER:
            case CSWClass::CLASS_INDEX_SITHLORD:
                nMasteryStrRef = STRREF_DARK_MASTERY_FORCE_POINTS;
                break;
            default:
                m_lblForceMastery.SetVisible(FALSE);
#ifdef _XBOX
                goto MasteryDone;
#else
                return;
#endif
            }
            m_lblForceMastery.SetVisible(TRUE);
            m_lblForceMastery.m_cText.m_cParams.SetStrRef(nMasteryStrRef);
        }
        else
        {
            m_lblForceMastery.SetVisible(FALSE);
        }
#ifdef _XBOX
MasteryDone:
        ;
#endif
    }
}

// Dead code: not in the PC executable
void CSWGuiInGameCharacter::UpdatePortraits()
{
}
// PC 0x0071C750 GOG 0x0071D690 Xbox 0x000F7210
void CSWGuiInGameCharacter::Draw(float fElapsed)
{
    SetStats();
    m_sldAlign.SetCurValue(m_sldAlign.m_nCurValue);
    return CSWGuiPanel::Draw(fElapsed);
}
// PC 0x0071C780 GOG 0x0071D6C0 Xbox 0x000F7240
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
// PC 0x0071C880 GOG 0x0071D7C0 Xbox 0x000F72F0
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
// PC 0x0071B190 GOG 0x0071AE90 Xbox 0x000F5900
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

// PC 0x0071B2C0 GOG 0x0071AD50 Xbox 0x000F5A30
void CSWGuiInGameCharacter::OnPanelRemoved()
{
    m_pShownCreature = NULL;
#ifndef _XBOX
    CSWGuiPanel::OnPanelRemoved();
#endif
}
// PC 0x0071B2D0 GOG 0x0071B3A0 Xbox 0x000F5A40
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
// PC 0x0071B360 GOG 0x0071B430 Xbox 0x000F5AD0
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

// Dead code: not in the PC executable
void CSWGuiInGameCharacter::OnChangeCharacter(CSWGuiControl* pControl)
{
}
// PC 0x0071B3B0 GOG 0x0071B480 Xbox 0x000F5B20
void CSWGuiInGameCharacter::SetLabelBonusPenaltyColour(CSWGuiLabel& lblStat,
                                                       int nBonus)
{
    if (nBonus > 0)
    {
        lblStat.m_cText.m_cParams.SetColor(CGuiInGame::COLOR_NEW_BONUS);
    }
    else if (nBonus < 0)
    {
        lblStat.m_cText.m_cParams.SetColor(CGuiInGame::COLOR_RED);
    }
    else
    {
#ifdef _XBOX
        lblStat.m_cText.m_cParams.SetColor(m_vStatColor);
#else
        lblStat.m_cText.m_cParams.SetColor(CGuiInGame::COLOR_NEW_TEXT);
#endif
    }
}

// PC 0x0071B400 GOG 0x0071B4D0 Xbox 0x000F5B80
void CSWGuiInGameCharacter::RotateCharacter(BOOL bLeft)
{
    m_pCreature->SetOrientation(
        YawPitchRoll(bLeft ? -10.0f : 10.0f, 0.0f, 0.0f) * m_pCreature->m_vOrientation);
}

#ifndef _XBOX
void CSWGuiInGameCharacter::RotateCharacterLeft(int nControl)
{
    m_pCreature->SetOrientation(
        YawPitchRoll(-10.0f, 0.0f, 0.0f) * m_pCreature->m_vOrientation);
}

void CSWGuiInGameCharacter::RotateCharacterRight(int nControl)
{
    m_pCreature->SetOrientation(
        YawPitchRoll(10.0f, 0.0f, 0.0f) * m_pCreature->m_vOrientation);
}

#endif

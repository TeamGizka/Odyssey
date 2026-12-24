#include "exobase.h"
#include "exoresman.h"
#include "appmanager.h"
#include "clientexoapp.h"
#include "nwccreaturestats.h"
#include "nwmessage.h"
#include "nwclass.h"
#include "exobase.h"
#include "aurcamera.h"
#include "nwsobject.h"
#include "swguilevelupchargen.h"
#include "swguileveluppanel.h"

#include "nwccreature.h"
#include "guiingame.h"
#include "aurscene.h"

// PC 0x00756EA0 GOG 0x00756CB0 Xbox 0x00134550
void CSWGuiLevelUpCharGen::OnPanelAdded()
{
#ifdef _XBOX
    m_pLevelUpPanel->SetCanCancel(m_nInputClass != INPUT_CLASS_GAME);
    m_pManager->AddPanel(m_pLevelUpPanel, SWGUI_PANEL_FLAG_PUSH_MODAL, TRUE);
#else
    m_pLevelUpPanel->SetCanCancel(m_nInputClass != INPUT_CLASS_GAME);
    m_pManager->AddPanel(m_pLevelUpPanel, SWGUI_PANEL_FLAG_PUSH_MODAL, TRUE);
    CSWGuiPanel::OnPanelAdded();
#endif
}
// PC 0x00756EE0 GOG 0x00756FA0 Xbox 0x00134580
void CSWGuiLevelUpCharGen::DetermineClass()
{
    CSWCLevelUpStats* pStats = m_pCreature->m_pStats;
    m_sClass = pStats->GetClassesString(10);
    m_sClass = m_sClass.Right(m_sClass.GetLength() - 1 - m_sClass.Find(10));
    m_sClass = m_sClass.Left(m_sClass.Find(40));
}
// PC 0x00756FE0 GOG 0x007570A0
void CSWGuiLevelUpCharGen::SetNameString(const CExoString& sName)
{
    m_sName = sName;
    CClientExoApp* pApp = g_pAppManager->m_pClientExoApp;
    CExoString sLevel = pApp->GetGUIString(STRREF_LEVEL_LABEL);
    {
        int nLevel = m_pCreature->m_pStats->GetLevel() + 1;
        CExoString sNumber(nLevel);
        sLevel = sLevel + sNumber;
    }
    m_lblName.m_cText.m_cParams.SetText(m_sName);
    m_lblClass.m_cText.m_cParams.SetText(m_sClass);
    m_lblLevelValue.m_cText.m_cParams.SetText(sLevel);
}
// PC 0x007570E0 GOG 0x007571A0 Xbox 0x001346F0
void CSWGuiLevelUpCharGen::AbilitiesChanged()
{
    CClientExoApp* pApp = g_pAppManager->m_pClientExoApp;
    CSWCCreature* pCreature = pApp->GetCreatureByGameObjectID(m_nCreatureId);

    if (pCreature != NULL)
    {
        pCreature->m_pStats->SetFortSavingThrow();
        pCreature->m_pStats->SetWillSavingThrow();
        pCreature->m_pStats->SetReflexSavingThrow();

        {
            CExoString sText(pCreature->GetStats()->m_aAbilities[5]);
            m_lblCharismaAbility.m_cText.m_cParams.SetText(sText);
        }
        {
            CExoString sText(pCreature->GetStats()->m_aAbilities[0]);
            m_lblStrengthAbility.m_cText.m_cParams.SetText(sText);
        }
        {
            CExoString sText(pCreature->GetStats()->m_aAbilities[3]);
            m_lblIntelligenceAbility.m_cText.m_cParams.SetText(sText);
        }
        {
            CExoString sText(pCreature->GetStats()->m_aAbilities[4]);
            m_lblWisdomAbility.m_cText.m_cParams.SetText(sText);
        }
        {
            CExoString sText(pCreature->GetStats()->m_aAbilities[2]);
            m_lblConstitutionAbility.m_cText.m_cParams.SetText(sText);
        }
        {
            CExoString sText(pCreature->GetStats()->m_aAbilities[1]);
            m_lblDexterityAbility.m_cText.m_cParams.SetText(sText);
        }

        unsigned char nLastClass = pCreature->m_pStats->GetNumClasses() - 1;
        unsigned char nClass = pCreature->m_pStats->GetClass(nLastClass);

        CSWCLevelUpStats* pStats = pCreature->GetStats();
        unsigned char nStat = pStats->m_nConstitution;
        CSWSCreatureStats* pServerStats = pCreature->GetServerCreature()->m_pStats;
        char nConMod = pServerStats->m_nConstitutionModifier;
        int nConDiff = pStats->CalcStatModifier(nStat) - nConMod;

        pStats = pCreature->GetStats();
        nStat = pStats->m_nWisdom;
        pServerStats = pCreature->GetServerCreature()->m_pStats;
        char nWisMod = pServerStats->m_nWisdomModifier;
        int nWisDiff = pStats->CalcStatModifier(nStat) - nWisMod;

        pStats = pCreature->GetStats();
        nStat = pStats->m_nCharisma;
        pServerStats = pCreature->GetServerCreature()->m_pStats;
        char nChaMod = pServerStats->m_nCharismaModifier;
        int nChaDiff = pStats->CalcStatModifier(nStat) - nChaMod;

        char nHitDie = g_pRules->m_lstClasses[nClass].m_nHitDie;
        pStats = pCreature->GetStats();
        nStat = pStats->m_nConstitution;
        char nHitPoints = m_pCreature->GetStats()->GetLevel() * nConDiff +
                          pStats->CalcStatModifier(nStat) + nHitDie;
        if (nHitPoints <= 1)
        {
            nHitPoints = 1;
        }
        short nHitPointsBase = m_pCreature->GetStats()->m_nHitPointsBase;
        pCreature->GetStats()->m_nHitPointsBase = nHitPointsBase + nHitDie;
        pCreature->GetStats()->m_nMaxHitPoints =
            m_pCreature->GetStats()->GetMaxHitPoints() + nHitPoints;
        pCreature->GetStats()->m_nCurrentHitPoints =
            m_pCreature->GetStats()->GetCurrentHitPoints() + nHitPoints;

        BOOL bJedi = CSWClass::IsJedi(nClass);
        if (bJedi)
        {
            char nForceDie = g_pRules->m_lstClasses[nClass].m_nForceDie;
            pStats = pCreature->GetStats();
            unsigned char nWisdom = pStats->m_nWisdom;
            char nForcePoints = m_pCreature->GetStats()->GetLevel() * nWisDiff +
                                pStats->CalcStatModifier(nWisdom) + nForceDie;
            nForcePoints = nForcePoints > 1 ? nForcePoints : 1;
            short nForcePointsBase = m_pCreature->GetStats()->m_nForcePointsBase;
            pCreature->GetStats()->m_nForcePointsBase = nForcePointsBase + nForceDie;
            short nMaxForcePoints = m_pCreature->GetStats()->GetMaxForcePoints();
            pCreature->GetStats()->m_nMaxForcePoints = nMaxForcePoints + nForcePoints;
            short nCurrentForcePoints =
                m_pCreature->GetStats()->m_nCurrentForcePoints +
                m_pCreature->GetStats()->m_nForcePointBonus;
            pCreature->GetStats()->m_nCurrentForcePoints = nCurrentForcePoints + nForcePoints;
        }

        {
            CExoString sText(pCreature->m_pStats->GetArmorClass(0));
            m_lblDefense.m_cText.m_cParams.SetText(sText);
        }
        {
            CExoString sText(pCreature->GetStats()->m_nFortitudeSave);
            m_lblNewFortitude.m_cText.m_cParams.SetText(sText);
        }
        {
            CExoString sText(pCreature->GetStats()->m_nReflexSave);
            m_lblNewReflex.m_cText.m_cParams.SetText(sText);
        }
        {
            CExoString sText(pCreature->m_pStats->GetMaxHitPoints());
            m_lblVitality.m_cText.m_cParams.SetText(sText);
        }
        {
            CExoString sText(pCreature->GetStats()->m_nWillSave);
            m_lblNewWill.m_cText.m_cParams.SetText(sText);
        }
    }
}
// PC 0x00757620 GOG 0x007576E0
void CSWGuiLevelUpCharGen::NewAbilityScores(int nStr, int nCha, int nInt,
                                            int nWis, int nCon, int nDex,
                                            int nPoints)
{
    CClientExoApp* pApp = g_pAppManager->m_pClientExoApp;
    CSWCCreature* pCreature = pApp->GetCreatureByGameObjectID(m_nCreatureId);

    if (pCreature != NULL)
    {
        pCreature->m_pStats->SetSTRBase(nStr);
        pCreature->m_pStats->SetCHABase(nCha);
        pCreature->m_pStats->SetINTBase(nInt);
        pCreature->m_pStats->SetWISBase(nWis);
        pCreature->m_pStats->SetCONBase(nCon);
        pCreature->m_pStats->SetDEXBase(nDex, TRUE);
        pCreature->m_pStats->m_nCreationStage = nPoints;
    }
}
// PC 0x007576C0 GOG 0x00757780 Xbox 0x00134C20
void CSWGuiLevelUpCharGen::ClearAbilities()
{
    CClientExoApp* pApp = g_pAppManager->m_pClientExoApp;
    CSWCCreature* pCreature = pApp->GetCreatureByGameObjectID(m_nCreatureId);

    if (pCreature != NULL)
    {
        pCreature->m_pStats->SetSTRBase(m_pCreature->m_pStats->m_aAbilities[0]);
        pCreature->m_pStats->SetCHABase(m_pCreature->m_pStats->m_aAbilities[5]);
        pCreature->m_pStats->SetINTBase(m_pCreature->m_pStats->m_aAbilities[3]);
        pCreature->m_pStats->SetWISBase(m_pCreature->m_pStats->m_aAbilities[4]);
        pCreature->m_pStats->SetCONBase(m_pCreature->m_pStats->m_aAbilities[2]);
        pCreature->m_pStats->SetDEXBase(m_pCreature->m_pStats->m_aAbilities[1],
                                        TRUE);
        pCreature->m_pStats->SetFortSavingThrow();
        pCreature->m_pStats->SetWillSavingThrow();
        pCreature->m_pStats->SetReflexSavingThrow();
        pCreature->m_pStats->m_nHitPointsBase =
            m_pCreature->m_pStats->m_nHitPointsBase;
        CSWCLevelUpStats* pStats = pCreature->m_pStats;
        pStats->m_nMaxHitPoints = m_pCreature->m_pStats->GetMaxHitPoints();
        pCreature->m_pStats->m_nCurrentHitPoints =
            m_pCreature->m_pStats->GetCurrentHitPoints();
        pCreature->m_pStats->m_nForcePointsBase =
            m_pCreature->m_pStats->m_nForcePointsBase;
        pCreature->m_pStats->m_nMaxForcePoints =
            m_pCreature->m_pStats->GetMaxForcePoints();
        pCreature->m_pStats->m_nCurrentForcePoints =
            m_pCreature->m_pStats->m_nCurrentForcePoints +
            m_pCreature->m_pStats->m_nForcePointBonus;
    }
}
// PC 0x00757850 GOG 0x00757910 Xbox 0x00134DB0
void CSWGuiLevelUpCharGen::ClearSkills()
{
    CClientExoApp* pApp = g_pAppManager->m_pClientExoApp;
    CSWCCreature* pCreature = pApp->GetCreatureByGameObjectID(m_nCreatureId);

    if (pCreature != NULL)
    {
        pCreature->m_pStats->m_nSkillPoints =
            m_pCreature->m_pStats->m_nSkillPoints;
        for (unsigned char i = 0; i < g_pRules->m_nNumSkills; i++)
        {
            pCreature->m_pStats->SetSkillRankBase(
                i, m_pCreature->m_pStats->GetSkillRank(i));
        }
    }
}
// PC 0x00757900 GOG 0x007579C0
void CSWGuiLevelUpCharGen::ClearPowers()
{
    CClientExoApp* pApp = g_pAppManager->m_pClientExoApp;
    CSWCCreature* pCreature = pApp->GetCreatureByGameObjectID(m_nCreatureId);

    if (pCreature != NULL)
    {
        pCreature->GetStats()->ClearKnownSpells();
        for (int nClass = 0; nClass < 2; nClass++)
        {
            for (unsigned char i = 0;
                 i < m_pCreature->m_pStats->GetNumberKnownSpells(nClass, 0); i++)
            {
                CSWCLevelUpStats* pOldStats = m_pCreature->m_pStats;
                CSWCLevelUpStats* pStats = pCreature->m_pStats;
                unsigned long nSpell = pOldStats->GetKnownSpell(nClass, 0, i);
                pStats->AddKnownSpell(nClass, nSpell);
            }
        }
    }
}
// PC 0x007579C0 GOG 0x00757A80
void CSWGuiLevelUpCharGen::BeginPlayGame()
{
    GetManager()->PopModalPanel();
    CSWGuiPanel* pPanel = m_pLevelUpPanel;
    pPanel->m_bDeferredRemoval = 0;
    pPanel->m_nExitState = EXITSTATE_DELETE;
    CClientExoApp* pApp = g_pAppManager->m_pClientExoApp;
    CSWCCreature* pCreature = pApp->GetCreatureByGameObjectID(m_nCreatureId);
    pCreature->m_pStats->GetClass(pCreature->m_pStats->m_nClassCount - 1);
    CSWCMessage* pMessage = g_pAppManager->m_pClientExoApp->GetSWCMessage();
    pMessage->SendPlayerToServer_LevelUp(m_pCreature->m_pStats,
                                         pCreature->m_pStats);
    pCreature->m_bLevelUpSent = 1;
    GetManager()->PopModalPanel();
    CSWGuiInGameCharacter* pCharacter = m_pInGameCharacter;
    m_bDeferredRemoval = 0;
    m_nExitState = EXITSTATE_DELETE;
    pCharacter->AttachModel();
    if (m_nInputClass == INPUT_CLASS_GAME &&
        g_pAppManager->m_pClientExoApp->GetPausedByCombat())
    {
        g_pAppManager->m_pClientExoApp->SetPausedByCombat(FALSE, 0, FALSE);
    }
    if (!g_bCreateAllGUIs && m_nInputClass != INPUT_CLASS_GUI)
    {
        pPanel = m_pInGameCharacter;
        pPanel->m_bDeferredRemoval = 0;
        pPanel->m_nExitState = EXITSTATE_DELETE;
        g_pAppManager->m_pClientExoApp->GetInGameGui()->m_apScreenPanels[2] = NULL;
        g_pExoSound->SetSoundMode(CExoSound::CEXOSOUND_MODE_GENERIC);
    }
    g_pAppManager->m_pClientExoApp->SetInputClass(m_nInputClass, TRUE);
}
// PC 0x00757AF0 GOG 0x00756CF0 Xbox 0x00135050
CSWGuiLevelUpCharGen::~CSWGuiLevelUpCharGen()
{
    delete m_pCreature;
    m_pCreature = 0;
}
// PC 0x00757DC0 GOG 0x00758F30 Xbox 0x00136E30
void CSWGuiLevelUpCharGen::HandleInputEvent(int nEvent, int nState)
{
    if (nState != 0 && (nEvent == GUIEVENT_B_BUTTON || nEvent == GUIEVENT_BACK_BUTTON))
    {
        m_pManager->PlayGuiSound(CSWGuiManager::GUISOUND_CLICKED_DEFAULT);
        HandleCancelButton();
    }
    return CSWGuiPanel::HandleInputEvent(nEvent, nState);
}

#ifdef _XBOX
void CSWGuiLevelUpCharGen::DisplayBackLabel(BOOL bEnabled)
{
}
#endif
// PC 0x00757E30 GOG 0x00757BD0 Xbox 0x00135800
int CSWGuiLevelUpCharGen::CopyCreatureStats(CSWCCreature* pFrom,
                                           CSWCCreature* pTo)
{
    CSWCLevelUpStats* pNewStats = pTo->m_pStats;
    CSWCLevelUpStats* pOldStats = pFrom->m_pStats;

    CExoString sName = pOldStats->GetFirstName() + " " + pOldStats->GetLastName();
    pNewStats->SetName(sName, "");
    pNewStats->m_cPortrait.CResRef::operator=(pOldStats->GetPortrait(FALSE));
    unsigned long nExperience = pOldStats->m_nExperience;
    pNewStats->m_nExperience = nExperience;
    unsigned char nPackage = pOldStats->m_nStartingPackage;
    pNewStats->m_nStartingPackage = nPackage;
    unsigned char nGender = pOldStats->m_nGender;
    pNewStats->m_nGender = nGender;
    pNewStats->m_nAlignmentGoodEvil = pOldStats->GetAlignment();
    pNewStats->SetBaseCNPCAlignment(pOldStats->m_nBaseCNPCAlignment);
    unsigned char nStrength = pOldStats->m_aAbilities[0];
    pNewStats->SetSTRBase(nStrength);
    unsigned char nDexterity = pOldStats->m_aAbilities[1];
    pNewStats->SetDEXBase(nDexterity, TRUE);
    unsigned char nConstitution = pOldStats->m_aAbilities[2];
    pNewStats->SetCONBase(nConstitution);
    unsigned char nIntelligence = pOldStats->m_aAbilities[3];
    pNewStats->SetINTBase(nIntelligence);
    unsigned char nWisdom = pOldStats->m_aAbilities[4];
    pNewStats->SetWISBase(nWisdom);
    unsigned char nCharisma = pOldStats->m_aAbilities[5];
    pNewStats->SetCHABase(nCharisma);
    pNewStats->m_nHitPointsBase = pOldStats->GetBaseHitPoints();
    pNewStats->m_nCurrentHitPoints = pOldStats->GetCurrentHitPoints();
    pNewStats->m_nMaxHitPoints = pOldStats->GetMaxHitPoints();
    pNewStats->m_nForcePointsBase = pOldStats->GetBaseForcePoints();
    pNewStats->m_nCurrentForcePoints = pOldStats->GetForcePoints();
    pNewStats->m_nMaxForcePoints = pOldStats->GetMaxForcePoints();

    for (unsigned char nClass = 0; nClass < pOldStats->m_nClassCount; nClass++)
    {
        pNewStats->m_nClassCount = nClass + 1;
        pNewStats->SetClass(nClass, pOldStats->GetClass(nClass));
        pNewStats->SetClassLevel(nClass, pOldStats->GetClassLevel(nClass));
        pNewStats->ClearKnownSpells(nClass);
        for (unsigned char nSpell = 0;
             nSpell < pOldStats->GetNumberKnownSpells(nClass, 0); nSpell++)
        {
            pNewStats->AddKnownSpell(
                nClass, pOldStats->GetKnownSpell(nClass, 0, nSpell));
        }
    }

    unsigned short nRace = pOldStats->m_nRace;
    pNewStats->m_nRace = nRace;
    pNewStats->m_sSubRace = pOldStats->m_sSubRace;
    unsigned char nSubraceIndex = pOldStats->m_nSubraceIndex;
    pNewStats->m_nSubraceIndex = nSubraceIndex;
    pNewStats->SetFortSavingThrow();
    pNewStats->SetWillSavingThrow();
    pNewStats->SetReflexSavingThrow();
    for (int nAttack = 0; nAttack < 4; nAttack++)
        pNewStats->m_nBaseAttackBonus = pOldStats->GetBaseAttackBonus();
    pNewStats->m_nAlignmentGoodEvil = pOldStats->GetAlignment();
    pNewStats->SetBaseCNPCAlignment(pOldStats->m_nBaseCNPCAlignment);
    pNewStats->ClearSkills();
    pNewStats->m_nSkillPoints = pOldStats->GetSkillPoints();
    for (unsigned char nSkill = 0; nSkill < g_pRules->m_nNumSkills; nSkill++)
        pNewStats->SetSkillRankBase(nSkill, pOldStats->GetSkillRank(nSkill));
    pNewStats->ClearFeats();
    for (unsigned short nIndex = 0;
         nIndex < (unsigned short)pOldStats->m_lstFeats.num; nIndex++)
    {
        unsigned short nFeat = pOldStats->GetFeat(nIndex);
        pNewStats->m_lstFeats.AddUnique(nFeat);
    }
    unsigned char nCreationStage = pOldStats->m_nCreationStage;
    pNewStats->m_nCreationStage = nCreationStage;
    pNewStats->m_nArmorClass = pOldStats->GetArmorClass(0);
    pNewStats->m_nArmorClass = pOldStats->GetArmorClass(0);
    return 1;
}
// PC 0x00758350 GOG 0x007580F0 Xbox 0x00135C90
void CSWGuiLevelUpCharGen::ClearFeats()
{
    CClientExoApp* pApp = g_pAppManager->m_pClientExoApp;
    CSWCCreature* pCreature = pApp->GetCreatureByGameObjectID(m_nCreatureId);

    if (pCreature != NULL)
    {
        pCreature->m_pStats->ClearFeats();
        for (unsigned short i = 0;
             i < (unsigned short)m_pCreature->m_pStats->m_lstFeats.num; i++)
        {
            CSWCLevelUpStats* pStats = pCreature->m_pStats;
            unsigned short nFeat = m_pCreature->m_pStats->GetFeat(i);
            pStats->m_lstFeats.AddUnique(nFeat);
        }
    }
}
// PC 0x007583C0 GOG 0x00758160 Xbox 0x00135D00
void CSWGuiLevelUpCharGen::CancelLevelUp()
{
    if (m_nInputClass != INPUT_CLASS_GAME)
    {
        CClientExoApp* pApp = g_pAppManager->m_pClientExoApp;
        CSWCCreature* pCreature =
            pApp->GetCreatureByGameObjectID(m_nCreatureId);
        CopyCreatureStats(m_pCreature, pCreature);
        m_pManager->PopModalPanel();
        m_pManager->PopModalPanel();
        CSWGuiPanel* pPanel = m_pLevelUpPanel;
        pPanel->m_bDeferredRemoval = 0;
        pPanel->m_nExitState = EXITSTATE_DELETE;
        CSWGuiInGameCharacter* pCharacter = m_pInGameCharacter;
        m_bDeferredRemoval = 0;
        m_nExitState = EXITSTATE_DELETE;
        pCharacter->AttachModel();
        if (!g_bCreateAllGUIs && m_nInputClass != INPUT_CLASS_GUI)
        {
            pPanel = m_pInGameCharacter;
            pPanel->m_bDeferredRemoval = 0;
            pPanel->m_nExitState = EXITSTATE_DELETE;
            g_pAppManager->m_pClientExoApp->GetInGameGui()
                ->m_apScreenPanels[2] = NULL;
        }
        g_pAppManager->m_pClientExoApp->SetInputClass(m_nInputClass, TRUE);
    }
}

// Dead code: not in the PC executable
void CSWGuiLevelUpCharGen::LevelUpCreature()
{
    CClientExoApp* pApp = g_pAppManager->m_pClientExoApp;
    CSWCCreature* pCreature = pApp->GetCreatureByGameObjectID(m_nCreatureId);
    if (pCreature != NULL)
    {
        CSWCLevelUpStats* pStats = pCreature->m_pStats;
        unsigned char nClass = pStats->GetNumClasses() - 1;
        pStats->SetClassLevel(nClass, pStats->GetClassLevel(nClass) + 1);
    }
}

// Dead code: not in the PC executable
void CSWGuiLevelUpCharGen::RemoveSubPanels()
{
    m_pManager->PopModalPanel();
    CSWGuiPanel* pPanel = m_pLevelUpPanel;
    pPanel->m_bDeferredRemoval = 0;
    pPanel->m_nExitState = EXITSTATE_DELETE;
    m_bDeferredRemoval = 0;
    m_nExitState = EXITSTATE_DELETE;
}

// Dead code: not in the PC executable
void CSWGuiLevelUpCharGen::HandleCancelButton()
{
    RemoveSubPanels();
    m_pInGameCharacter->AttachModel();
}
// PC 0x00758490 GOG 0x00758230 Xbox 0x00135DD0
CSWGuiLevelUpCharGen::CSWGuiLevelUpCharGen(CSWGuiManager* pManager,
                                         OBJECT_ID nCreature,
                                         CSWCCreature* pCreature)
    : CSWGuiPanel(pManager)
{
    CClientExoApp* pApp = g_pAppManager->m_pClientExoApp;
    CSWCCreature* pOriginal = pApp->GetCreatureByGameObjectID(nCreature);
    m_pManager = pApp->GetSWGuiManager();
    m_pCreature = new CSWCCreature;
    m_nCreatureId = nCreature;
    CopyCreatureStats(pOriginal, m_pCreature);
    LevelUpCreature();
    DetermineClass();
#ifdef _XBOX
    StartLoadFromLayout("MAINCG_x");
#else
    StartLoadFromLayout("MAINCG_p");
#endif
    InitControl(m_lblTitle, "MAIN_TITLE_LBL", TRUE);
    InitControl(m_lblName, "LBL_NAME", TRUE);
    InitControl(m_lblClass, "LBL_CLASS", TRUE);
    InitControl(m_lblLevelValue, "LBL_LEVEL_VAL", TRUE);
    InitControl(m_lblStrength, "STR_LBL", TRUE);
    InitControl(m_lblDexterity, "DEX_LBL", TRUE);
    InitControl(m_lblConstitution, "CON_LBL", TRUE);
    InitControl(m_lblIntelligence, "INT_LBL", TRUE);
    InitControl(m_lblWisdom, "WIS_LBL", TRUE);
    InitControl(m_lblCharisma, "CHA_LBL", TRUE);
    InitControl(m_lblStrengthAbility, "STR_AB_LBL", TRUE);
    InitControl(m_lblDexterityAbility, "DEX_AB_LBL", TRUE);
    InitControl(m_lblConstitutionAbility, "CON_AB_LBL", TRUE);
    InitControl(m_lblIntelligenceAbility, "INT_AB_LBL", TRUE);
    InitControl(m_lblWisdomAbility, "WIS_AB_LBL", TRUE);
    InitControl(m_lblCharismaAbility, "CHA_AB_LBL", TRUE);
    InitControl(m_lblVitality, "LBL_VIT", TRUE);
    InitControl(m_lblDefense, "LBL_DEF", TRUE);
    InitControl(m_lblNewWill, "NEW_WILL_LBL", TRUE);
    InitControl(m_lblNewReflex, "NEW_REFL_LBL", TRUE);
    InitControl(m_lblNewFortitude, "NEW_FORT_LBL", TRUE);
    InitControl(m_lblBevelLeft, "LBL_BEVEL_L", TRUE);
    InitControl(m_lblBevelMiddle, "LBL_BEVEL_M", TRUE);
    InitControl(m_lblBevelRight, "LBL_BEVEL_R", TRUE);
    InitControl(m_lblFortitude, "LBL_FORTITUDE", TRUE);
    InitControl(m_lblReflex, "LBL_REFLEX", TRUE);
    InitControl(m_lblWill, "LBL_WILL", TRUE);
    InitControl(m_viewModel, "MODEL_LBL", TRUE);
    InitControl(m_lblPortrait, "PORTRAIT_LBL", TRUE);
#ifdef _XBOX
    InitControl(m_lblA, "LBL_A", TRUE);
    InitControl(m_lblB, "LBL_B", TRUE);
    InitControl(m_lblBack, "LBL_BACK", TRUE);
    InitControl(m_lblAccept, "LBL_ACCEPT", TRUE);
#endif
    InitControl(m_lblStatsBack, "LBL_STATSBACK", TRUE);
    InitControl(m_lblStatsBorder, "LBL_STATSBORDER", TRUE);
    InitControl(m_lblPortBorder, "LBL_PORTBORDER", TRUE);
    InitControl(m_lblVitName, "LBL_VIT_NAME", TRUE);
    InitControl(m_lblDefName, "LBL_DEF_NAME", TRUE);
    InitControl(m_lblBar, "LBL_BAR1", TRUE);
    StopLoadFromLayout();
    m_lblTitle.m_cText.m_cParams.SetStrRef(1071);
    m_pLevelUpPanel = new CSWGuiLevelUpPanel(m_pManager, m_nCreatureId);
    m_pLevelUpPanel->m_pParent = this;
    SetNameString(m_pCreature->GetName());
    AbilitiesChanged();
    {
        CResRef* pPortrait = &pOriginal->GetPortrait(TRUE);
        m_lblPortrait.m_cBorder.m_cParams.SetFillImage(*pPortrait, FALSE);
    }
    CSWGuiScene& cScene = m_viewModel.m_cScene;
    CAurScene* pScene = cScene.m_pScene;
    CAurCamera* pCamera = cScene.m_pCamera;
    if (g_bDo3DGUIs)
    {
        pScene->SpawnRoom("gui3D_room", Vector(), Quaternion(0, 0, 0, 1));
        cScene.AddModel("charrec_light", -1);
        pCreature->Setup3DScene(m_viewModel, pOriginal, NULL, TRUE);
        pCreature->AttachToScene(pScene);
        pCreature->SetPosition(Vector());
        CAurBehaviorAttachTranslate* pNode = (CAurBehaviorAttachTranslate*)pCamera->GetBehavior(CAurBehavior::TYPE_ATTACH_TRANSLATE);
        if (pNode != NULL)
        {
            pNode->m_nWorldSpace = 1;
            pNode->m_vTranslation = Vector(0.0f, 0.0f, pCreature->GetHeadHeightOffset());
        }
    }
    m_nInputClass = g_pAppManager->m_pClientExoApp->GetInputClass();
}

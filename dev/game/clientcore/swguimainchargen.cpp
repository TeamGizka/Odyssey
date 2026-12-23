#include <string.h>
#include "aurcamera.h"

#include "exobase.h"
#include "exoresman.h"
#include "appmanager.h"
#include "clientexoapp.h"
#include "nwccreature.h"
#include "swgui.h"
#include "swguimainchargen.h"
#include "swguiportraitchargen.h"
#include "swguiquickpanel.h"
#include "swguiclassselection.h"
#include "swguicustompanel.h"

#include "aurscene.h"
#include "nwccreaturestats.h"
#include "nwclass.h"

static inline void SetPortraitImage(CSWGuiLabel* pLabel,
                                    const CResRef& cPortrait)
{
    pLabel->m_cBorder.m_cParams.SetFillImage(cPortrait, FALSE);
}
// PC 0x006EA760  Xbox 0x00124570
void CSWGuiMainCharGen::SetVisiblePanel(int nPanel)
{
    if (nPanel != m_nVisiblePanel)
    {
        m_pManager->PopModalPanel();
        switch (m_nVisiblePanel)
        {
        case 1:
            m_pManager->RemovePanel(m_pQuickOrCustom);
            break;
        case 2:
            m_pManager->RemovePanel(m_pQuick);
            break;
        case 3:
            m_pManager->RemovePanel(m_pCustom);
            break;
        default:
            m_nVisiblePanel = 4;
            break;
        }
        if (m_nVisiblePanel != 4)
        {
            switch (nPanel)
            {
            case 1:
                m_pManager->AddPanel(m_pQuickOrCustom, CSWGuiManager::PANEL_MODE_BACKGROUND, TRUE);
                break;
            case 2:
                m_pManager->AddPanel(m_pQuick, CSWGuiManager::PANEL_MODE_BACKGROUND, TRUE);
                break;
            case 3:
                m_pManager->AddPanel(m_pCustom, CSWGuiManager::PANEL_MODE_BACKGROUND, TRUE);
                break;
            default:
                m_nVisiblePanel = 4;
                break;
            }
            if (m_nVisiblePanel != 4)
            {
                m_nVisiblePanel = nPanel;
            }
        }
    }
}
#ifndef _XBOX
void CSWGuiMainCharGen::OnPanelAdded()  // PC 0x006EA810  Xbox 0x00125200
{
    m_pManager->AddPanel(m_pQuickOrCustom, CSWGuiManager::PANEL_MODE_BACKGROUND, TRUE);
    CSWGuiPanel::OnPanelAdded();
}
#endif
void CSWGuiMainCharGen::RemoveSubPanels()  // PC 0x006EA830  Xbox 0x00124620
{
    m_pManager->PopModalPanel();
#ifndef _XBOX
    if (m_pManager->PanelExists(m_pCustom) != 0)
#endif
    {
        CSWGuiPanel* pPanel = m_pCustom;
        pPanel->m_bDeferredRemoval = 0;
        pPanel->m_nExitState = EXITSTATE_DELETE;
    }
#ifndef _XBOX
    else
    {
        delete m_pCustom;
        m_pCustom = NULL;
    }
    if (m_pManager->PanelExists(m_pQuickOrCustom) != 0)
#endif
    {
        CSWGuiPanel* pPanel = m_pQuickOrCustom;
        pPanel->m_bDeferredRemoval = 0;
        pPanel->m_nExitState = EXITSTATE_DELETE;
    }
#ifndef _XBOX
    else
    {
        delete m_pQuickOrCustom;
        m_pQuickOrCustom = NULL;
    }
    if (m_pManager->PanelExists(m_pQuick) != 0)
#endif
    {
        CSWGuiPanel* pPanel = m_pQuick;
        pPanel->m_bDeferredRemoval = 0;
        pPanel->m_nExitState = EXITSTATE_DELETE;
    }
#ifndef _XBOX
    else
    {
        delete m_pQuick;
        m_pQuick = NULL;
    }
#endif
    m_pManager->PopModalPanel();
    m_bDeferredRemoval = 0;
    m_nExitState = EXITSTATE_DELETE;
}
// PC 0x006EA910  Xbox 0x00124690
void CSWGuiMainCharGen::DetermineClass()
{
    CSWCLevelUpStats* pStats = m_pCreature->m_pStats;

    m_sClass = pStats->GetClassesString(' ');
    m_sClass = m_sClass.Left(m_sClass.Find('(', 0));
}

#ifndef _XBOX
void CSWGuiMainCharGen::SetNameString(const CExoString& sName)  // PC 0x006EA9B0
{
    m_sName = sName;
    m_lblName.m_cText.m_cParams.SetText(m_sName);
    m_lblClass.m_cText.m_cParams.SetText(m_sClass);
}
#endif
// PC 0x006EA9F0  Xbox 0x00124730
void CSWGuiMainCharGen::PortraitChanged()
{
    SetPortraitImage(&m_lblPortrait, m_pCreature->GetPortrait(FALSE));
    m_lblPortrait.m_cText.m_cParams.SetText("");
    CAurCamera* pCamera = m_viewModel.m_cScene.m_pCamera;
    CCAppearanceInfo cAppearance = *m_pCreature->m_pAppearance;
    cAppearance.m_nAppearance = m_pCreature->m_pStats->m_nAppearance;
    if (g_bDo3DGUIs)
    {
        m_pCreature->SetAppearance(&cAppearance, 3, TRUE);
        m_pCreature->AttachToScene(m_viewModel.m_cScene.m_pScene);
        m_pCreature->SetPosition(Vector());
        CAurBehaviorAttachTranslate* pNode = (CAurBehaviorAttachTranslate*)pCamera->GetBehavior(CAurBehavior::TYPE_ATTACH_TRANSLATE);
        if (pNode != NULL)
        {
            pNode->m_nWorldSpace = 1;
            pNode->m_vTranslation =
                Vector(0.0f, 0.0f, m_pCreature->GetHeadHeightOffset());
        }
    }
    Vector vCamera(2.5f, 0.0f, m_pCreature->GetHeadHeightOffset());
    pCamera->SetPosition(vCamera);
    vCamera -= Vector(0.0f, 0.0f, 1.0f);
    vCamera.Normalize();
    pCamera->SetOrientation(
        YawPitchRoll(Yaw(vCamera) + 180.0f, 90.0f - Pitch(vCamera), 0.0f));
}

inline unsigned char& CSWCLevelUpStats::MainCharGenAbility(int nAbility)
{
    return m_aAbilities[nAbility];
}
// PC 0x006EAC30  Xbox 0x00124A10
void CSWGuiMainCharGen::AbilitiesChanged()
{
    CSWClass* pClass;
    CSWCLevelUpStats* pStats;

    m_pCreature->m_pStats->SetFortSavingThrow();
    m_pCreature->m_pStats->SetWillSavingThrow();
    m_pCreature->m_pStats->SetReflexSavingThrow();
    {
        pStats = m_pCreature->m_pStats;
        CExoString sText(pStats->MainCharGenAbility(CSWCCreatureStats::ABILITY_CHARISMA));
        m_lblCharismaAbility.m_cText.m_cParams.SetText(sText);
    }
    {
        pStats = m_pCreature->m_pStats;
        CExoString sText(pStats->MainCharGenAbility(CSWCCreatureStats::ABILITY_STRENGTH));
        m_lblStrengthAbility.m_cText.m_cParams.SetText(sText);
    }
    {
        pStats = m_pCreature->m_pStats;
        CExoString sText(pStats->MainCharGenAbility(CSWCCreatureStats::ABILITY_INTELLIGENCE));
        m_lblIntelligenceAbility.m_cText.m_cParams.SetText(sText);
    }
    {
        pStats = m_pCreature->m_pStats;
        CExoString sText(pStats->MainCharGenAbility(CSWCCreatureStats::ABILITY_WISDOM));
        m_lblWisdomAbility.m_cText.m_cParams.SetText(sText);
    }
    {
        pStats = m_pCreature->m_pStats;
        CExoString sText(pStats->MainCharGenAbility(CSWCCreatureStats::ABILITY_CONSTITUTION));
        m_lblConstitutionAbility.m_cText.m_cParams.SetText(sText);
    }
    {
        pStats = m_pCreature->m_pStats;
        CExoString sText(pStats->MainCharGenAbility(CSWCCreatureStats::ABILITY_DEXTERITY));
        m_lblDexterityAbility.m_cText.m_cParams.SetText(sText);
    }
    pStats = m_pCreature->m_pStats;
    unsigned char nDexterity = pStats->m_nDexterity;
    int nDefense = (char)(pStats->CalcStatModifier(nDexterity) +
                          pStats->m_nDexterityBonus) +
                   10;
    for (int i = 0; i < m_pCreature->m_pStats->m_nClassCount; i++)
    {
        pClass = &g_pRules->m_lstClasses[m_pCreature->m_pStats->GetClass(i)];
        pStats = m_pCreature->m_pStats;
        unsigned char nLevel = pStats->GetClassLevel(i);
        nDefense += pClass->GetArmorBonus(nLevel);
    }
    pStats = m_pCreature->m_pStats;
    pStats->m_nArmorClass = nDefense;
    CSWCLevelUpStats* pStats2 = m_pCreature->m_pStats;
    unsigned char nHitDie = pClass->m_nHitDie;
    short nHitPoints = pStats2->m_nHitPointsBase;
    unsigned char nConstitution = pStats2->m_nConstitution;
    int nVitality =
        nHitDie + nHitPoints + pStats2->CalcStatModifier(nConstitution);
    {
        short nArmorClass = m_pCreature->m_pStats->GetArmorClass(0);
        CExoString sText(nArmorClass);
        m_lblDefense.m_cText.m_cParams.SetText(sText);
    }
    {
        pStats = m_pCreature->m_pStats;
        CExoString sText(pStats->m_nFortitudeSave);
        m_lblNewFortitude.m_cText.m_cParams.SetText(sText);
    }
    {
        pStats = m_pCreature->m_pStats;
        CExoString sText(pStats->m_nReflexSave);
        m_lblNewReflex.m_cText.m_cParams.SetText(sText);
    }
    m_lblVitality.m_cText.m_cParams.SetText(nVitality);
    {
        pStats = m_pCreature->m_pStats;
        CExoString sText(pStats->m_nWillSave);
        m_lblNewWill.m_cText.m_cParams.SetText(sText);
    }
}
// PC 0x006EB010  Xbox 0x00124DF0
void CSWGuiMainCharGen::ClearAbilities()
{
    m_lblCharismaAbility.m_cText.m_cParams.SetText("");
    m_lblStrengthAbility.m_cText.m_cParams.SetText("");
    m_lblIntelligenceAbility.m_cText.m_cParams.SetText("");
    m_lblWisdomAbility.m_cText.m_cParams.SetText("");
    m_lblConstitutionAbility.m_cText.m_cParams.SetText("");
    m_lblDexterityAbility.m_cText.m_cParams.SetText("");
    m_pCreature->m_pStats->SetSTRBase(8);
    CSWCLevelUpStats* pStats = m_pCreature->m_pStats;
    pStats->SetINTBase(8);
    m_pCreature->m_pStats->SetWISBase(8);
    m_pCreature->m_pStats->SetCONBase(8);
    m_pCreature->m_pStats->SetDEXBase(8, TRUE);
    m_pCreature->m_pStats->SetCHABase(8);
    m_pCreature->m_pStats->SetFortSavingThrow();
    m_pCreature->m_pStats->SetWillSavingThrow();
    m_pCreature->m_pStats->SetReflexSavingThrow();
    m_lblDefense.m_cText.m_cParams.SetText("");
    m_lblNewFortitude.m_cText.m_cParams.SetText("");
    m_lblNewReflex.m_cText.m_cParams.SetText("");
    m_lblVitality.m_cText.m_cParams.SetText("");
    m_lblNewWill.m_cText.m_cParams.SetText("");
    m_pCreature->m_pStats->ClearPackage();
}
// PC 0x006EB320  Xbox 0x00125100
void CSWGuiMainCharGen::BeginPlayGame()
{
    RemoveSubPanels();
    m_pClassSelection->BeginPlayGame();
}
// PC 0x006EB340  Xbox 0x00125120
void CSWGuiMainCharGen::Draw(float fTimeStep)
{
    if (m_pCreature != NULL && g_bDo3DGUIs && (m_bNeedsDraw) != 0)
    {
        CAurObject* pHead = m_pCreature->GetAnimationBase()->GetModel(CSWCObject::MODEL_SLOT_DEFAULT);
        CAurScene* pScene = m_viewModel.m_cScene.m_pScene;
        if (pHead->GetScene() != pScene)
        {
            m_pCreature->AttachToScene(m_viewModel.m_cScene.m_pScene);
            CAurBehaviorAttachTranslate* pNode =
                (CAurBehaviorAttachTranslate*)m_viewModel.m_cScene.m_pCamera->GetBehavior(CAurBehavior::TYPE_ATTACH_TRANSLATE);
            if (pNode != NULL)
            {
                pNode->m_nWorldSpace = 1;
                pNode->m_vTranslation =
                    Vector(0.0f, 0.0f, m_pCreature->GetHeadHeightOffset());
            }
        }
        m_pCreature->CGPauseCycle(fTimeStep, FALSE);
    }
    return CSWGuiPanel::Draw(fTimeStep);
}
// PC 0x006EB420  Xbox 0x00125270
CSWGuiMainCharGen::CSWGuiMainCharGen(CSWGuiManager* pManager,
                                     CSWCCreature* pCreature,
                                     CSWGuiClassSelection* pClassSelection)
    : CSWGuiPanel(pManager)
{
    m_pClassSelection = pClassSelection;
    m_pManager = g_pAppManager->m_pClientExoApp->GetSWGuiManager();
    m_pCreature = pCreature;
    DetermineClass();
    StartLoadFromLayout("MAINCG");
    InitControl(m_lblTitle, "MAIN_TITLE_LBL", TRUE);
    InitControl(m_lblName, "LBL_NAME", TRUE);
    InitControl(m_lblClass, "LBL_CLASS", TRUE);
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
    InitControl(m_lblNewWill, "NEW_WILL_LBL", TRUE);
    InitControl(m_lblNewReflex, "NEW_REFL_LBL", TRUE);
    InitControl(m_lblNewFortitude, "NEW_FORT_LBL", TRUE);
    InitControl(m_lblBevelLeft, "LBL_BEVEL_L", TRUE);
    InitControl(m_lblBevelMiddle, "LBL_BEVEL_M", TRUE);
    InitControl(m_lblBevelRight, "LBL_BEVEL_R", TRUE);
    InitControl(m_lblFortitude, "LBL_FORTITUDE", TRUE);
    InitControl(m_lblReflex, "LBL_REFLEX", TRUE);
    InitControl(m_lblWill, "LBL_WILL", TRUE);
#ifdef _XBOX
    InitControl(m_lblA, "LBL_A", TRUE);
    InitControl(m_lblB, "LBL_B", TRUE);
#endif
    InitControl(m_lblVitality, "LBL_VIT", TRUE);
    InitControl(m_lblDefense, "LBL_DEF", TRUE);
#ifdef _XBOX
    InitControl(m_lblBack, "LBL_BACK", TRUE);
    InitControl(m_lblAccept, "LBL_ACCEPT", TRUE);
#endif
    InitControl(m_viewModel, "MODEL_LBL", TRUE);
    InitControl(m_lblPortrait, "PORTRAIT_LBL", TRUE);
    StopLoadFromLayout();
    m_pQuickOrCustom = new CSWGuiQuickOrCustomPanel(m_pManager, m_pCreature);
    m_pQuickOrCustom->m_pMainCharGen = this;
    m_pQuick = new CSWGuiQuickPanel(m_pManager, m_pCreature);
    m_pQuick->m_pMainCharGen = this;
    m_pCustom = new CSWGuiCustomPanel(m_pManager, m_pCreature);
    m_pCustom->SetParentPanel(this);
    m_nVisiblePanel = 1;
    SetNameString("");
    SetPortraitImage(&m_lblPortrait, m_pCreature->GetPortrait(FALSE));
    CAurScene* pScene = m_viewModel.m_cScene.m_pScene;
    CAurCamera* pCamera = m_viewModel.m_cScene.m_pCamera;
    if (g_bDo3DGUIs)
    {
        pScene->SpawnRoom("gui3D_room", Vector(), Quaternion(0, 0, 0, 1));
        m_viewModel.m_cScene.AddModel("charrec_light", -1);
        m_pCreature->Setup3DScene(m_viewModel, NULL, NULL, FALSE);
        m_pCreature->AttachToScene(pScene);
        m_pCreature->SetPosition(Vector());
        CAurBehaviorAttachTranslate* pNode = (CAurBehaviorAttachTranslate*)pCamera->GetBehavior(CAurBehavior::TYPE_ATTACH_TRANSLATE);
        if (pNode != NULL)
        {
            pNode->m_nWorldSpace = 1;
            pNode->m_vTranslation =
                Vector(0.0f, 0.0f, m_pCreature->GetHeadHeightOffset());
        }
    }
}

#ifdef _XBOX
// Xbox 0x00125220
void CSWGuiMainCharGen::HandleInputEvent(int nEvent, int nState)
{
    if (nState && (nEvent == GUIEVENT_CANCEL || nEvent == GUIEVENT_CANCEL_ALTERNATE))
    {
        m_pManager->PlayGuiSound(CSWGuiManager::GUISOUND_CLICK);
        m_pManager->PopModalPanel();
        m_bDeferredRemoval = 0;
        m_nExitState = CSWGuiPanel::EXITSTATE_DELETE;
    }
    CSWGuiPanel::HandleInputEvent(nEvent, nState);
}
// PC 0x006EA810  Xbox 0x00125200
void CSWGuiMainCharGen::OnPanelAdded()
{
    m_pManager->AddPanel(m_pQuickOrCustom, CSWGuiManager::PANEL_MODE_BACKGROUND, TRUE);
}
#endif

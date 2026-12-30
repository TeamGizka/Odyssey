#include "ccreature.h"
#include "cclientexoapp.h"
#include "FloatyManager.h"
#include "cparty.h"
#include "m2da.h"
#include "rules.h"
#include "resgff.h"
#include "../Shared/Logging.h"
#include "coptions.h"
#include "netlayer.h"
#include "cportrait.h"
#include "AnimationEvent.h"
#include "ceffect.h"
#include "GameModeController.h"
#include "animationgroups.h"
#include "cvisualeffectsmanager.h"
#include "IGraphicsInterface.h"

static bool s_bThrottleUpdates = true;

int CCCreature::s_nGlobalMaxTimeBeforeDecay = 60000;

static BOOL s_bUseAttach = TRUE;

static const int s_aWeaponSlots[] = { INVENTORY_SLOT_MAIN, INVENTORY_SLOT_OFFHAND, INVENTORY_SLOT_RANGEDAMMO };

// PC 0x0069E320
Messages::MessageType* AcquireItemMessage::GetType() const
{
    return GetStaticType();
}

// PC 0x0069E360
Messages::MessageType* DropItemMessage::GetType() const
{
    return GetStaticType();
}

// PC 0x0069E3A0
Messages::MessageType* UnequipItemMessage::GetType() const
{
    return GetStaticType();
}

// PC 0x0069E3E0
Messages::MessageType* SwitchWeaponSetMessage::GetType() const
{
    return GetStaticType();
}

// PC 0x0069E420
void SwitchWeaponSetMessage::RegisterType() const
{
    if (GetStaticType()->m_nId == -1)
    {
        GameMessage::RegisterType();
    }
}

// PC 0x0069E480
void CCCreature::SetIsHero(bool a_bIsHero)
{
    m_bIsHero = a_bIsHero;
}

// PC 0x0069E490
void CCCreature::CreateFloaty()
{
    if (m_pFloaty == NULL)
    {
        m_pFloaty = FloatyManager::GetInstance()->CreateFloaty(this, FLOATY_TYPE_STATS);
    }
}

// PC 0x0069E4C0
void CCCreature::ReleaseFloaty()
{
    if (m_pFloaty != NULL)
    {
        FloatyManager::GetInstance()->RemoveFloaty(m_pFloaty);
        m_pFloaty = NULL;
    }
}

// PC 0x0069E4F0
void CCCreature::CreateSelectionFloaty()
{
    if (m_pSelectionFloaty == NULL)
    {
        m_pSelectionFloaty = FloatyManager::GetInstance()->CreateFloaty(this, FLOATY_TYPE_SELECTION);
    }
}

// PC 0x0069E520
void CCCreature::ReleaseSelectionFloaty()
{
    if (m_pSelectionFloaty != NULL)
    {
        FloatyManager::GetInstance()->RemoveFloaty(m_pSelectionFloaty);
        m_pSelectionFloaty = NULL;
    }
}

// PC 0x0069E5B0
bool CCCreature::HandleAttachPointEvent(AnimationEvent* pEvent)
{
    if (m_NodeAttachSystem.m_oidAttachTo != INVALID_OBJECT_ID && s_bUseAttach)
    {
        bool bUseNodeRotation = pEvent->m_nType == ANIMATION_EVENT_ATTACH_POINT_ROTATION;
        ECBase::ECString sAttachSpeed(pEvent->m_szParameter);
        float fAttachSpeed = sAttachSpeed.AsFLOAT();
        if (fAttachSpeed > 0.0f)
        {
            m_NodeAttachSystem.AttachToTarget(bUseNodeRotation);
        }
        m_NodeAttachSystem.SetAttachSpeed(fAttachSpeed);
    }
    return true;
}

// PC 0x0069E690
bool CCCreature::IsRightHandEvent(AnimationEvent* a_pEvent) const
{
    ECBase::ECString sParameter((const wchar_t*)a_pEvent->m_nParameter);
    return sParameter.Find(L"|Left", 0) == -1;
}

// PC 0x0069E720
bool CCCreature::IsPlayHitEvent(AnimationEvent* a_pEvent) const
{
    ECBase::ECString sParameter((const wchar_t*)a_pEvent->m_nParameter);
    return sParameter.Find(L"|PlayHit", 0) >= 0;
}

// PC 0x0069E7B0
int CCCreature::GetWeaponSoundMaterial(AnimationEvent* a_pEvent, const bool* a_pbRightHand) const
{
    bool bRightHand;
    if (a_pbRightHand != NULL)
    {
        bRightHand = *a_pbRightHand;
    }
    else
    {
        bRightHand = IsRightHandEvent(a_pEvent);
    }
    if (bRightHand)
    {
        return m_nRightHandSoundMaterial;
    }
    return m_nLeftHandSoundMaterial;
}

// PC 0x0069E8E0
bool CCCreature::GetLoadSoundParameters(AnimationEvent* a_pEvent, SoundEventParameters& a_Parameters) const
{
    a_Parameters.m_nType = SOUND_PARAMETER_TYPE_MATERIAL;
    a_Parameters.m_nKey = SOUND_EVENT_LOAD;
    a_Parameters.m_nValue = GetWeaponSoundMaterial(a_pEvent, NULL);
    return true;
}

// PC 0x0069E910
bool CCCreature::GetFireSoundParameters(AnimationEvent* a_pEvent, SoundEventParameters& a_Parameters) const
{
    a_Parameters.m_nType = SOUND_PARAMETER_TYPE_MATERIAL;
    a_Parameters.m_nKey = SOUND_EVENT_FIRE;
    a_Parameters.m_nValue = GetWeaponSoundMaterial(a_pEvent, NULL);
    return true;
}

// PC 0x0069E940
bool CCCreature::GetSwishSoundParameters(AnimationEvent* a_pEvent, SoundEventParameters& a_Parameters) const
{
    a_Parameters.m_nType = SOUND_PARAMETER_TYPE_MATERIAL;
    a_Parameters.m_nKey = SOUND_EVENT_SWISH;
    a_Parameters.m_nValue = GetWeaponSoundMaterial(a_pEvent, NULL);
    return true;
}

// PC 0x0069E970
bool CCCreature::GetEquipSoundParameters(AnimationEvent* a_pEvent, SoundEventParameters& a_Parameters, bool a_bRightHand) const
{
    a_Parameters.m_nType = SOUND_PARAMETER_TYPE_MATERIAL;
    a_Parameters.m_nKey = SOUND_EVENT_SHEATH;
    a_Parameters.m_nValue = GetWeaponSoundMaterial(a_pEvent, &a_bRightHand);
    return true;
}

// PC 0x0069E9A0
bool CCCreature::GetUnequipSoundParameters(AnimationEvent* a_pEvent, SoundEventParameters& a_Parameters, bool a_bRightHand) const
{
    a_Parameters.m_nType = SOUND_PARAMETER_TYPE_MATERIAL;
    a_Parameters.m_nKey = SOUND_EVENT_UNSHEATH;
    a_Parameters.m_nValue = GetWeaponSoundMaterial(a_pEvent, &a_bRightHand);
    return true;
}

// PC 0x0069E9D0
PartLookAtController* CCCreature::GetLookAtController()
{
    if (m_pLookAtController == NULL)
    {
        m_pLookAtController = new PartLookAtController(this);
    }
    return m_pLookAtController;
}

// PC 0x0069EA50
void CCCreature::SetLookAtEnabled(bool a_bEnabled)
{
    if (m_bLookAtEnabled)
    {
        if (!a_bEnabled && GetLookAtController() != NULL)
        {
            GetLookAtController()->Clear();
        }
        m_bLookAtEnabled = a_bEnabled;
    }
    else
    {
        m_bLookAtEnabled = a_bEnabled;
    }
}

// PC 0x0069EAA0
void CCCreature::SetLookAtTarget(unsigned int a_oidTarget, int a_nPriority)
{
    GetLookAtController()->SetLookAtTarget(a_oidTarget, a_nPriority);
}

// PC 0x0069EAC0
void CCCreature::SetLookAtDirection(float a_fYaw, float a_fPitch)
{
    GetLookAtController()->SetLookAtDirection(a_fYaw, a_fPitch);
}

// PC 0x0069EAF0
void CCCreature::UpdateLookAt(float a_fDeltaTime)
{
    if (m_bLookAtEnabled && GetLookAtController() != NULL)
    {
        GetLookAtController()->ApplyGameLogicTargetting(a_fDeltaTime);
    }
}

// PC 0x0069EB30
void CCCreature::OnEffectsChanged()
{
    m_bEffectsChanged = true;
}

// PC 0x0069EBB0
void CCCreature::SetMovementEnabled(bool a_bEnabled)
{
    m_nMovementEnabled = a_bEnabled;
    UpdateMovementEnabled(a_bEnabled);
}

// PC 0x0069EBD0
void CCCreature::RefreshMovementEnabled()
{
    UpdateMovementEnabled(m_nMovementEnabled > 0);
}

// PC 0x0069ED50
bool CCCreature::UpdatePortrait()
{
    bool bResult = true;
    if (m_pPortrait != NULL)
    {
        bResult = m_pPortrait->Update(false, true, true);
    }
    return bResult;
}

// PC 0x0069ED70
Messages::MessageType* HideAbilityHeaderMessage::GetType() const
{
    return GetStaticType();
}

// PC 0x0069EE10
float CCCreature::GetControllerHeight() const
{
    return GetHeightOffset(0) < 1.7f ? GetHeightOffset(0) : 1.7f;
}

// PC 0x0069EE60
void CCCreature::SetTurning(bool a_bTurning)
{
    m_bTurnStateSet = true;
    m_bTurning = a_bTurning;
}

// PC 0x0069EE80
BOOL CCCreature::AddStartConversationCommand(unsigned int a_oidTarget, BOOL a_bAddToFront, BOOL a_bStatic, const ECBase::ECString& a_sDialogFile)
{
    CDataArrays* pParameters = new CDataArrays();
    pParameters->SetObjectID(0, a_oidTarget);
    pParameters->SetString(0, a_sDialogFile);
    AddCommand(COMMAND_TYPE_START_CONVERSATION, pParameters, a_bAddToFront, a_bStatic, FALSE, ADD_BEHAVIOR_DEFAULT, true);
    return TRUE;
}

// PC 0x0069F030
bool CCCreature::IsHumanoidAppearance(int a_nAppearanceType)
{
    bool bHumanoid = false;
    ECBase::ECString sModelTree;
    if (g_pRules != NULL && g_pRules->Get2DAString(TWODA_APPEARANCE, a_nAppearanceType, TWODA_COLUMN_COMBAT_MODEL_TREE, sModelTree))
    {
        if (sModelTree.Find("combat_humanoid") != -1)
        {
            bHumanoid = true;
        }
    }
    return bHumanoid;
}

// PC 0x0069F170
int CCCreature::GetLevelOfDetail() const
{
    return CCObject::GetLevelOfDetail();
}

// PC 0x0069F180
bool CCCreature::SetLevelOfDetail(int nLevelOfDetail)
{
    bool bChanged;
    if (m_pPendingAppearance != NULL)
    {
        bChanged = true;
    }
    else
    {
        bChanged = CCObject::SetLevelOfDetail(nLevelOfDetail);
    }
    if (bChanged)
    {
        UpdateVisibility();
    }
    return bChanged;
}

// PC 0x0069F1D0
void CCCreature::SetWeaponState(int nWeaponState)
{
    CCObject::SetWeaponState(nWeaponState);
}

// PC 0x0069F1E0
void CCCreature::SetPlotDestination(bool a_bPlotDestination)
{
    if (m_bPlotDestination != a_bPlotDestination)
    {
        m_bPlotDestination = a_bPlotDestination;
        UpdatePlotIcon();
    }
}

// PC 0x0069F3A0
void CCCreature::PushPreConversationAppearance()
{
    if (m_pPreConversationAppearance != NULL)
    {
        delete m_pPreConversationAppearance;
        m_pPreConversationAppearance = NULL;
    }
    m_pPreConversationAppearance = new CAppearance();
    *m_pPreConversationAppearance = *m_pAppearance;
}

// PC 0x0069F440
void CCCreature::InitHeartbeat(float a_fInterval)
{
    m_fHeartbeatInterval = a_fInterval;
    m_fHeartbeatTimer = 0.0f;
}

// PC 0x0069F460
void CCCreature::EndHeartbeat()
{
    m_fHeartbeatInterval = 0.0f;
    m_fHeartbeatTimer = 0.0f;
}

// PC 0x0069F470
bool CCCreature::ReleasePortrait()
{
    if (m_pPortrait != NULL)
    {
        delete m_pPortrait;
        m_pPortrait = NULL;
    }
    return true;
}

// PC 0x0069F530
int CCCreature::CombineAttackResults(int a_nMainResult, int a_nOffResult)
{
    int nResult = COMBAT_RESULT_INVALID;
    if (a_nMainResult == COMBAT_RESULT_CRITICALHIT)
    {
        a_nMainResult = COMBAT_RESULT_HIT;
    }
    if (a_nOffResult == COMBAT_RESULT_CRITICALHIT)
    {
        a_nOffResult = COMBAT_RESULT_HIT;
    }
    else if (a_nOffResult == COMBAT_RESULT_INVALID)
    {
        return a_nMainResult;
    }
    if (a_nMainResult == COMBAT_RESULT_INVALID)
    {
        return a_nOffResult;
    }
    if (a_nMainResult == COMBAT_RESULT_HIT)
    {
        if (a_nOffResult == COMBAT_RESULT_HIT || a_nOffResult == COMBAT_RESULT_MISS)
        {
            nResult = COMBAT_RESULT_HIT;
        }
    }
    else if (a_nMainResult == COMBAT_RESULT_MISS)
    {
        if (a_nOffResult == COMBAT_RESULT_HIT)
        {
            nResult = COMBAT_RESULT_HIT;
        }
        else if (a_nOffResult == COMBAT_RESULT_MISS)
        {
            nResult = COMBAT_RESULT_MISS;
        }
    }
    else if (a_nMainResult == COMBAT_RESULT_DEATHBLOW)
    {
        nResult = COMBAT_RESULT_HIT;
    }
    return nResult;
}

// PC 0x0069F590
void CCCreature::SetEffectsVisible(bool bVisible)
{
    CCObject::SetEffectsVisible(bVisible);
    if (bVisible)
    {
        GetLookAtController()->Enable();
    }
    else
    {
        GetLookAtController()->Disable();
    }
}

// PC 0x0069F810
bool NodeAttachSystem::IsAttached() const
{
    return m_pAttachInfo != NULL && m_pAttachInfo->m_fAttachSpeed > VECTOR_EPSILON;
}

// PC 0x0069FD40
Messages::Message* SwitchWeaponSetMessage::Clone() const
{
    return new SwitchWeaponSetMessage(*this);
}

// PC 0x0069FDB0
const ECBase::ECString& SwitchWeaponSetMessage::GetName() const
{
    static ECBase::ECString s_sName(L"SwitchWeaponSetMessage");
    return s_sName;
}

// PC 0x0069FE20
CCCreatureStats* CCCreature::GetPlayerStats()
{
    if (m_attrStats.GetValue()->m_pPlayerStats != NULL)
    {
        return m_attrStats.GetValue();
    }
    return NULL;
}

// PC 0x0069FFB0
void CCCreature::SetHighlightable(bool bHighlightable)
{
    CCObject::SetHighlightable(bHighlightable);
    CCPlaceable* pPlaceable = g_pAppManager->GetPlaceableById(m_nLinkedPlaceableId);
    if (pPlaceable != NULL && pPlaceable->m_bLinked)
    {
        pPlaceable->SetHighlightable(bHighlightable);
    }
}

// PC 0x0069FFF0
void CCCreature::SetHovered(bool bHovered)
{
    m_bHovered = bHovered;
    UpdateHighlight();
    CCPlaceable* pPlaceable = g_pAppManager->GetPlaceableById(m_nLinkedPlaceableId);
    if (pPlaceable != NULL && pPlaceable->m_bLinked)
    {
        pPlaceable->SetHovered(bHovered);
    }
}

// PC 0x006A0040
void CCCreature::UpdateLookAtForAnimation()
{
    AnimBase* pAnimBase = GetAnimBase();
    if (pAnimBase != NULL)
    {
        if (CAnimationGroups::IsLookAtDisabled(pAnimBase->m_nIdleAnimation))
        {
            GetLookAtController()->EnableImmediately();
        }
        else if (GetLookAtController()->m_nState != LOOKAT_STATE_DISABLED && GetLookAtController()->m_nState != LOOKAT_STATE_ENABLING)
        {
            GetLookAtController()->Disable();
        }
    }
}

// PC 0x006A00D0
void CCCreature::SetEquipmentEffectsActive(bool a_bActive)
{
    unsigned int nItems = m_attrEquipment.GetValue()->GetSize();
    unsigned int i = 0;
    if (a_bActive)
    {
        for (; i < nItems; i++)
        {
            CCItem* pItem = m_attrEquipment.GetValue()->GetItemAt(i);
            if (pItem != NULL)
            {
                pItem->ApplyAllEffects(false);
            }
        }
    }
    else
    {
        for (; i < nItems; i++)
        {
            CCItem* pItem = m_attrEquipment.GetValue()->GetItemAt(i);
            if (pItem != NULL)
            {
                pItem->EndAllEffects();
            }
        }
    }
}

// PC 0x006A0160
AttackImpactData* CCCreature::GetMainHandAttackImpact()
{
    return m_ScriptEvents.GetAttackImpact(0);
}

// PC 0x006A0170
AttackImpactData* CCCreature::GetOffHandAttackImpact()
{
    return m_ScriptEvents.GetAttackImpact(1);
}

// PC 0x006A0180
CommandEventData* CCCreature::GetCommandData()
{
    return m_ScriptEvents.GetCommandData();
}

// PC 0x006A0190
void CCCreature::OnOrientationChanged()
{
    CCObject::OnOrientationChanged();
    SetTurning(false);
}

// PC 0x006A01B0
void CCCreature::EnableWeaponTrail(bool a_bEnable)
{
    AnimBase* pAnimBase = GetAnimBase();
    if (pAnimBase != NULL)
    {
        m_bWeaponTrailEnabled = a_bEnable;
        pAnimBase->EnableWeaponTrail(a_bEnable);
    }
}

// PC 0x006A01E0
int CCCreature::GetRandomIdleTwitch()
{
    int nAnimation = 0;
    int nGameMode = g_pAppManager->GetGameMode();
    if (nGameMode >= GM_EXPLORE && (nGameMode <= GM_COMBAT || nGameMode == GM_GUI))
    {
        nAnimation = rand() % ANIMATION_IDLE_TWITCH_COUNT + ANIMATION_IDLE_TWITCH_V1;
    }
    return nAnimation;
}

// PC 0x006A0480
CCObject* CCCreature::GetAttackTarget(AttackImpactData* a_pImpact)
{
    if (a_pImpact == NULL)
    {
        return NULL;
    }
    return g_pAppManager->GetObjectById(a_pImpact->m_nTargetId);
}

// PC 0x006A04A0
bool CCCreature::GetAttackImpactSoundParameters(AnimationEvent* a_pEvent, SoundEventParameters& a_Parameters)
{
    int nKey = 0;
    int nValue = 0;
    int nExtraValue = 0;
    AttackImpactData* pImpact;
    if (IsRightHandEvent(a_pEvent))
    {
        pImpact = GetMainHandAttackImpact();
    }
    else
    {
        pImpact = GetOffHandAttackImpact();
    }
    if (pImpact != NULL)
    {
        int nResult = pImpact->m_nAttackResult;
        if (nResult == COMBAT_RESULT_INVALID || nResult == COMBAT_RESULT_MISS || nResult == COMBAT_RESULT_NO_IMPACT)
        {
            return true;
        }
        CCObject* pTarget = GetAttackTarget(pImpact);
        if (pTarget != NULL)
        {
            if (pTarget->AsCreature() != NULL)
            {
                nValue = pTarget->AsCreature()->m_nArmorSoundType;
                nKey = SOUND_IMPACT_CREATURE;
                nExtraValue = GetWeaponSoundMaterial(a_pEvent, NULL);
            }
            else if (pTarget->AsPlaceable() != NULL)
            {
                nValue = GetWeaponSoundMaterial(a_pEvent, NULL);
                nKey = SOUND_IMPACT_PLACEABLE;
                nExtraValue = pTarget->AsPlaceable()->m_nAppearanceType;
            }
        }
    }
    a_Parameters.m_nType = SOUND_PARAMETER_TYPE_IMPACT;
    a_Parameters.m_nKey = nKey;
    a_Parameters.m_nValue = nValue;
    a_Parameters.m_nExtraValue = nExtraValue;
    return true;
}

// PC 0x006A0590
int CCCreature::GetGroundSoundMaterial() const
{
    return m_nGroundMaterial & 0x0F;
}

// PC 0x006A05A0
int CCCreature::GetGroundSoundVariant() const
{
    return m_nGroundMaterial >> 4;
}

// PC 0x006A0DF0
void CCCreature::SetAnimatePosition()
{
    m_pAnimBase->m_bMoving = true;
    SetMovementEnabled(false);
    m_bAnimatePosition = true;
}

// PC 0x006A0E10
void CCCreature::OnAnimatedMoveEnd()
{
    SetMovementEnabled(true);
    ClearAnimatePosition();
}

// PC 0x006A0E30
void CCCreature::AdjustMovementEnabled(bool a_bEnable)
{
    bool bWasEnabled = m_nMovementEnabled > 0;
    m_nMovementEnabled += a_bEnable ? 1 : -1;
    bool bEnabled = m_nMovementEnabled > 0;
    if (bWasEnabled != bEnabled)
    {
        UpdateMovementEnabled(bEnabled);
    }
}

// PC 0x006A0E70
bool CCCreature::IsSelectable() const
{
    return CCObject::IsSelectable() && (m_attrIsInParty.GetValue() || m_nStealthMode == 0);
}

// PC 0x006A0EA0
void CCCreature::SetSelectable(bool bSelectable)
{
    if (bSelectable != CCObject::m_bSelectable)
    {
        CCObject::SetSelectable(bSelectable);
        if (bSelectable)
        {
            m_fSelectionTimer = -1.0f;
        }
    }
}

// PC 0x006A0ED0
void CCCreature::ApplyToWeapons(void (*a_pFunction)(CCItem* a_pItem))
{
    for (unsigned int i = 0; i < 3; i++)
    {
        int nSlot = s_aWeaponSlots[i];
        CCItem* pItem = m_attrEquipment.GetValue()->GetItemInSlot(nSlot);
        if (pItem != NULL)
        {
            a_pFunction(pItem);
        }
    }
}

// PC 0x006A0F10
void CCCreature::SetEffectsActive(bool a_bActive)
{
    if (a_bActive)
    {
        ApplyAllEffects(false);
        for (unsigned int nSlot = 0; nSlot < NUM_EQUIPMENT_SLOTS; nSlot++)
        {
            CCItem* pItem = m_attrEquipment.GetValue()->GetItemInSlot(nSlot);
            if (pItem != NULL)
            {
                pItem->ApplyAllEffects(false);
            }
        }
    }
    else
    {
        EndAllEffects();
        for (unsigned int nSlot = 0; nSlot < NUM_EQUIPMENT_SLOTS; nSlot++)
        {
            CCItem* pItem = m_attrEquipment.GetValue()->GetItemInSlot(nSlot);
            if (pItem != NULL)
            {
                pItem->EndAllEffects();
            }
        }
    }
}

// PC 0x006A2150
void CCCreature::StopMotion()
{
    AnimBase* pAnimBase = GetAnimBase();
    if (pAnimBase != NULL)
    {
        pAnimBase->m_MotionController.StopMotion();
    }
}

// PC 0x006A2170
void CCCreature::SetTag(const ECBase::ECString& a_sTag)
{
    CCObject::SetTag(a_sTag);
    m_attrDisplayTag.Set(m_sTag);
}

// PC 0x006A21A0
float CCCreature::GetPersonalSpace() const
{
    if (m_pAppearance != NULL)
    {
        return m_pAppearance->m_fPersonalSpace;
    }
    return 0.0f;
}

// PC 0x006A2570
Path* CCCreature::GetPath() const
{
    return m_MovementController.GetPath();
}

// PC 0x006A2580
bool CCCreature::IsInCombat() const
{
    return m_pCombatController->m_nCombatState == COMBAT_STATE_COMBAT;
}

// PC 0x006A25A0
bool CCCreature::IsHumanoid() const
{
    bool bHumanoid = false;
    if (m_pAppearance != NULL)
    {
        unsigned short nAppearanceType = m_pAppearance->m_nAppearanceType;
        bHumanoid = IsHumanoidAppearance(nAppearanceType);
    }
    return bHumanoid;
}

// PC 0x006A25C0
void CCCreature::HandleEvent(int nEvent, void* pSource, void* pData, int nParam1, int nParam2)
{
    if (nEvent == EVENT_TYPE_DISCONNECT_PLAYER)
    {
        g_pAppManager->m_pNetLayer->DisconnectPlayer(m_nPartyOwnerId, 63227, TRUE, TRUE);
    }
    else if (nEvent == EVENT_TYPE_DESTROY)
    {
        if (m_bIsHero != true)
        {
            CCObject::HandleEvent(nEvent, pSource, pData, nParam1, nParam2);
        }
    }
    else if (nEvent == EVENT_TYPE_SUMMON_CREATURE)
    {
        CScriptEvent* pEvent = (CScriptEvent*)pData;
        float fX = pEvent->GetFloat(0);
        float fY = pEvent->GetFloat(1);
        float fZ = pEvent->GetFloat(2);
        CCCreature* pCreature = g_pAppManager->GetCreatureById(pEvent->GetObjectID(0));
        CCArea* pArea = GetCurrentArea();
        if (pCreature != NULL && pArea != NULL)
        {
            Math::Vector3f vPosition(fX, fY, fZ);
            pCreature->AddToArea(pArea, vPosition, 0);
        }
        if (pEvent != NULL)
        {
            delete pEvent;
        }
    }
    else
    {
        CCObject::HandleEvent(nEvent, pSource, pData, nParam1, nParam2);
    }
}

// PC 0x006A27B0
BOOL CCCreature::LoadFromTemplate(const CResRef& a_resTemplate, bool a_bLoadInventory, const ECBase::ECString* a_pTag)
{
    CExoGFF* pGFF = new CExoGFF(a_resTemplate, RESTYPE_UTC);
    if (!pGFF->m_bLoaded)
    {
        delete pGFF;
        ECBase::ECString sTemplate(a_resTemplate.GetResRefStr());
        EC_LOG(EC::LogType_Error, L"Creature template %ls doesn't exist.", sTemplate.CStr());
        return FALSE;
    }
    CResStruct cTopLevelStruct;
    pGFF->GetTopLevelStruct(&cTopLevelStruct);
    ReadDataFromGFF(pGFF, &cTopLevelStruct, a_bLoadInventory ? 9 : 1);
    m_sTemplateResRef = a_resTemplate.GetResRefStr();
    if (a_pTag != NULL && a_pTag->GetLength() != 0)
    {
        SetTag(*a_pTag);
    }
    delete pGFF;
    return TRUE;
}

// PC 0x006A2900
BOOL CCCreature::LoadTemplate(const CResRef& a_resTemplate, int a_nReason, const ECBase::ECString* a_pTag)
{
    bool bApplyAppearance = m_bApplyAppearance;
    m_bApplyAppearance = false;
    BOOL bLoaded = LoadFromTemplate(a_resTemplate, false, a_pTag);
    m_bApplyAppearance = bApplyAppearance;
    if (bLoaded)
    {
        InitializeCreature(a_nReason);
        return TRUE;
    }
    return FALSE;
}

// PC 0x006A2960
bool CCCreature::IsInDialog()
{
    bool bResult = false;
    GameModeController* pController = g_pAppManager->m_pGameModeController;
    GameMode* pMode = pController->m_pCurrentMode;
    if (pMode != NULL && pMode->m_nMode == GM_DIALOG)
    {
        bResult = static_cast<GameModeDialog*>(pController->GetMode(GM_DIALOG))->IsParticipant(GetId());
    }
    return bResult;
}

// PC 0x006A29A0
void CCCreature::ResetInventory()
{
    m_attrInventory.Set(new Inventory(GetId(), 9, 12));
}

// PC 0x006A2A20
void CCCreature::StopMovement()
{
    GetPath()->Clear();
    m_MovementController.SetMovementMode(MOVEMENT_MODE_NONE);
}

// PC 0x006A2B40
void CCCreature::GetEquippedWeaponIds(unsigned int& a_oidMainHand, unsigned int& a_oidOffHand)
{
    a_oidMainHand = m_attrEquipment.GetValue()->GetItemIdInSlot(INVENTORY_SLOT_MAIN);
    a_oidOffHand = m_attrEquipment.GetValue()->GetItemIdInSlot(INVENTORY_SLOT_OFFHAND);
}

// PC 0x006A2B80
BOOL CCCreature::IsHostileTo(unsigned int a_nTarget) const
{
    BOOL bHostile = FALSE;
    CGroupManager* pGroupManager = g_pAppManager->m_pGroupManager;
    if (pGroupManager != NULL)
    {
        bHostile = pGroupManager->IsObjectHostile(GetId(), a_nTarget);
    }
    return bHostile;
}

// PC 0x006A2CC0
CCParty* CCCreature::GetParty() const
{
    CCPlayer* pPlayer = g_pAppManager->m_pPlayer;
    if (pPlayer != NULL)
    {
        return pPlayer->m_pParty;
    }
    return NULL;
}

// PC 0x006A2CE0
bool CCCreature::IsPartyMember() const
{
    if (GetParty() != NULL)
    {
        return GetParty()->IsMember(m_idSelf.GetValue()) == TRUE ? true : false;
    }
    return false;
}

// PC 0x006A2E60
CCItem* CCCreature::FindItemWithTag(const ECBase::ECString& a_sTag)
{
    CCItem* pItem = m_attrInventory.GetValue()->FindItemWithTag(a_sTag);
    if (pItem == NULL)
    {
        pItem = m_attrEquipment.GetValue()->FindItemWithTag(a_sTag);
    }
    return pItem;
}

// PC 0x006A2EE0
void CCCreature::OnItemAdded(CCItem* a_pItem)
{
    if (GetParty() != NULL && GetParty()->IsMember(m_idSelf.GetValue()))
    {
        ItemPossessor::OnItemAdded(a_pItem);
    }
    else
    {
        ScopedInventoryFlags flags(INVENTORY_FLAG_NO_PLAYER_NOTIFY);
        ItemPossessor::OnItemAdded(a_pItem);
    }
}

// PC 0x006A2FA0
void CCCreature::OnItemRemoved(CCItem* a_pItem)
{
    if (GetParty() == NULL || GetParty()->IsMember(m_idSelf.GetValue()))
    {
        ItemPossessor::OnItemRemoved(a_pItem);
    }
    else
    {
        ScopedInventoryFlags flags(INVENTORY_FLAG_NO_PLAYER_NOTIFY);
        ItemPossessor::OnItemRemoved(a_pItem);
    }
}

// PC 0x006A3650
unsigned char CCCreature::GetGender() const
{
    return m_pAppearance->m_nBodyType;
}

// PC 0x006A3660
BOOL CCCreature::IsControlLocked() const
{
    if (m_attrStats.GetValue() != NULL)
    {
        return GetCurrentHealth() <= 0;
    }
    return TRUE;
}

// PC 0x006A3710
void CCCreature::ClearTactics()
{
    if (m_attrTactics.GetValue() != NULL)
    {
        PartyTactics* pTactics = m_attrTactics.GetValue();
        if (pTactics != NULL)
        {
            delete pTactics;
        }
        m_attrTactics.Set(NULL);
    }
}

// PC 0x006A3750
BOOL CCCreature::IsImmortal() const
{
    bool bDeathBlow = GetCurrentCommandType() == COMMAND_TYPE_DEATHBLOW;
    return m_bImmortal != FALSE || bDeathBlow;
}

// PC 0x006A3920
void CCCreature::AddInteractCommand(unsigned int a_oidTarget, bool a_bInitiator, bool a_bSkipReposition)
{
    CSAIMaster* pAIMaster = g_pAppManager->m_pServerAIMaster;
    CSCommandHandler* pCommandHandler = pAIMaster->m_pCommandHandler;
    if (pCommandHandler != NULL)
    {
        CDataArrays* pParameters = new CDataArrays();
        pParameters->SetObjectID(0, a_oidTarget);
        pParameters->SetInteger(0, m_nInteractionId);
        pParameters->SetInteger(1, m_nInteractionPose);
        pParameters->SetInteger(2, m_nInteractionLoops);
        pParameters->SetBool(2, a_bInitiator);
        pParameters->SetBool(4, m_bInteractionPlayExit);
        pParameters->SetBool(1, a_bSkipReposition);
        CSAICommand* pCommand = pCommandHandler->NewCommand();
        pCommand->SetCommandId(COMMAND_TYPE_INTERACT);
        pCommand->m_pParameters = pParameters;
        AddCommand(pCommand, TRUE, ADD_BEHAVIOR_DEFAULT);
    }
}

// PC 0x006A3A30
bool CCCreature::CanBleed() const
{
    C2DASource* pAppearance = g_pRules->m_p2DArrays->Get2DA(TWODA_APPEARANCE);
    unsigned short nAppearanceType = m_pAppearance->m_nAppearanceType;
    BOOL bCanBleed = TRUE;
    pAppearance->GetInteger(nAppearanceType, TWODA_COLUMN_CAN_BLEED, bCanBleed);
    return bCanBleed != FALSE;
}

// PC 0x006A3A80
int CCCreature::GetDecayBehaviour() const
{
    C2DASource* pAppearance = g_pRules->m_p2DArrays->Get2DA(TWODA_APPEARANCE);
    unsigned short nAppearanceType = m_pAppearance->m_nAppearanceType;
    int nDecayBehaviour = 0;
    pAppearance->GetInteger(nAppearanceType, TWODA_COLUMN_DECAY_BEHAVIOUR, nDecayBehaviour);
    return nDecayBehaviour;
}

// PC 0x006A3B90
void CCCreature::SetCommandDataFromEffect(CGameEffect* a_pEffect)
{
    if (a_pEffect->m_nAbilityId != 0)
    {
        CommandEventData* pCommandData = GetCommandData();
        if (pCommandData != NULL)
        {
            pCommandData->m_nCommandType = a_pEffect->m_nAbilityId;
            pCommandData->m_nTarget = a_pEffect->GetObjectID(1);
        }
    }
}

// PC 0x006A3C30
int CCCreature::GetWeaponStyle() const
{
    if (m_pCombatController != NULL)
    {
        return m_pCombatController->m_nWeaponStyle;
    }
    return 0;
}

// PC 0x006A3C50
void CCCreature::SlideToPosition(const Math::Vector3f& a_vPosition)
{
    if ((GetEffectFlags() & 1) == 0)
    {
        AnimBase* pAnimBase = GetAnimBase();
        if (pAnimBase != NULL)
        {
            pAnimBase->m_bHasTargetPosition = false;
            pAnimBase->m_bHasTargetFacing = false;
            pAnimBase->m_bMoving = true;
            pAnimBase->m_vTargetPosition = a_vPosition;
            pAnimBase->m_bHasTargetPosition = true;
            pAnimBase->m_nMotionType = SLIDE_MOTION_TIME;
        }
    }
}

// PC 0x006A3CB0
bool CCCreature::IsSliding() const
{
    AnimBase* pAnimBase = GetAnimBase();
    if (pAnimBase != NULL)
    {
        return pAnimBase->m_bMoving;
    }
    return false;
}

// PC 0x006A3CD0
void CCCreature::ClearMotion()
{
    AnimBase* pAnimBase = GetAnimBase();
    if (pAnimBase != NULL)
    {
        pAnimBase->ClearMotionTargets();
        pAnimBase->m_nMotionType = 0;
    }
}

// PC 0x006A3DC0
bool CCCreature::IsInMeleeRange(CCObject* a_pTarget)
{
    bool bInRange = true;
    if (a_pTarget->m_nObjectType == C_OBJECT_TYPE_CREATURE)
    {
        float fRange = GetCombinedPersonalSpace(this, a_pTarget) + 1.2f;
        Math::Vector3f vDelta = a_pTarget->GetPosition(m_vPosition);
        vDelta = m_vPosition - vDelta;
        vDelta.z = 0.0f;
        float fDistance = sqrtf(vDelta.y * vDelta.y + vDelta.x * vDelta.x + vDelta.z * vDelta.z);
        float fMaxRange = fRange + 1.0f;
        if (fDistance > fMaxRange)
        {
            bInRange = false;
        }
    }
    return bInRange;
}

// PC 0x006A3E80
bool CCCreature::IsCloseToCamera() const
{
    if (!CCObject::IsCloseToCamera())
    {
        return false;
    }
    if (GetParty() == NULL)
    {
        return false;
    }
    if (m_bPerceivedByParty)
    {
        return true;
    }
    return false;
}

// PC 0x006A3EB0
void CCCreature::LoadEquipmentLayout()
{
    C2DASource* pLayouts = g_pRules->m_p2DArrays->Get2DA(TWODA_EQUIPMENT_LAYOUT);
    if (pLayouts == NULL)
    {
        return;
    }
    int nRows = pLayouts->GetRowCount();
    for (int nRow = 0; nRow < nRows; nRow++)
    {
        ECBase::ECString sTag;
        pLayouts->GetStringByRowId(nRow, TWODA_COLUMN_TAG, sTag);
        if (m_sTag == sTag || nRow == 0)
        {
            int nLayout;
            BOOL bEnableWeaponSets;
            pLayouts->GetIntegerByRowId(nRow, TWODA_COLUMN_LAYOUT, nLayout);
            pLayouts->GetIntegerByRowId(nRow, TWODA_COLUMN_ENABLE_WEAPON_SETS, bEnableWeaponSets);
            m_attrEquipmentLayout.Set(nLayout);
            m_attrCanSwitchWeaponSets.Set(bEnableWeaponSets != FALSE);
            pLayouts->GetIntegerByRowId(nRow, TWODA_COLUMN_AVAILABLE_EQUIPMENT_SLOTS, m_nAvailableEquipmentSlots);
        }
    }
}

// PC 0x006A40D0
bool CCCreature::GetAttackResult(int* a_pResult, int* a_pHands)
{
    int nMainResult = COMBAT_RESULT_INVALID;
    int nOffResult = COMBAT_RESULT_INVALID;
    AttackImpactData* pMainImpact = GetMainHandAttackImpact();
    if (pMainImpact != NULL)
    {
        nMainResult = pMainImpact->m_nAttackResult;
    }
    AttackImpactData* pOffImpact = GetOffHandAttackImpact();
    if (pOffImpact != NULL)
    {
        nOffResult = pOffImpact->m_nAttackResult;
    }
    if (nMainResult == COMBAT_RESULT_INVALID && nOffResult == COMBAT_RESULT_INVALID)
    {
        return false;
    }
    if (nMainResult == COMBAT_RESULT_DEATHBLOW || nOffResult == COMBAT_RESULT_DEATHBLOW)
    {
        return false;
    }
    if (nMainResult == COMBAT_RESULT_CRITICALHIT)
    {
        nMainResult = COMBAT_RESULT_HIT;
    }
    if (nOffResult == COMBAT_RESULT_CRITICALHIT)
    {
        nOffResult = COMBAT_RESULT_HIT;
    }
    *a_pHands = ATTACK_HAND_BOTH;
    if (GetWeaponStyle() == WEAPONSTYLE_DUAL)
    {
        *a_pHands = ((nMainResult == COMBAT_RESULT_HIT) | (nMainResult == COMBAT_RESULT_MISS) | (nMainResult == COMBAT_RESULT_BACKSTAB))
            | (((nOffResult == COMBAT_RESULT_HIT) | (nOffResult == COMBAT_RESULT_MISS) | (nOffResult == COMBAT_RESULT_BACKSTAB)) << 1);
    }
    *a_pResult = CombineAttackResults(nMainResult, nOffResult);
    return true;
}

// PC 0x006A41A0
int CCCreature::PlayAttackAnimation(int a_nAnimation)
{
    if (!IsAnimationLooping(a_nAnimation))
    {
        a_nAnimation = ANIMATION_ATTACK_V1;
    }
    float fSpeed = 1.0f;
    int nLength = GetAnimationLength(a_nAnimation);
    int nBlendTime = GetBlendTime(nLength, -2.0f);
    if (m_pCombatController != NULL)
    {
        int nDuration = m_pCombatController->m_nAttackDuration;
        if (nDuration > 0)
        {
            nBlendTime = GetBlendTime(nDuration, -2.0f);
            fSpeed = (float)(nLength - nBlendTime) / nDuration;
            nLength = nBlendTime + nDuration;
        }
    }
    PlayAnimation(a_nAnimation, fSpeed, (float)(1000.0 / nBlendTime), true);
    return nLength - nBlendTime;
}

// PC 0x006A4270
int CCCreature::GetMapPinFlags() const
{
    unsigned int nPlayerId = g_pAppManager == NULL ? INVALID_OBJECT_ID : g_pAppManager->GetPlayerCreatureId();
    int nFlags = nPlayerId == GetId() ? MAP_PIN_FLAG_PLAYER : 0;
    return nFlags + (m_attrShowAsAllyOnMap.GetValue() ? MAP_PIN_FLAG_ALLY : 0) +
        (m_attrIsInParty.GetValue() ? MAP_PIN_FLAG_PARTY : 0) +
        (m_attrIsHostile.GetValue() ? MAP_PIN_FLAG_HOSTILE : 0);
}

// PC 0x006A4440
static bool IsDroppable(CCItem* a_pItem)
{
    return a_pItem->m_bDroppable;
}

// PC 0x006A42E0
void CCCreature::UpdateAlwaysUpdate()
{
    m_bSelectionPending = false;
    Graphics::IModel* pModel = GetModel();
    if (pModel != NULL)
    {
        if ((pModel->GetFlags() & Graphics::MODEL_FLAG_IN_VIEW) != 0
            || (m_pAppearance != NULL && m_pAppearance->m_nAppearanceType == APPEARANCE_WISP))
        {
            m_bSelectionPending = true;
        }
        else if (m_nGroundRingVfx != -1)
        {
            CCObject* pRing = g_pAppManager->GetObjectById(m_nGroundRingVfx);
            if (pRing != NULL)
            {
                Graphics::IModel* pRingModel = pRing->GetModel();
                if (pRingModel != NULL && (pRingModel->GetFlags() & Graphics::MODEL_FLAG_IN_VIEW) != 0)
                {
                    m_bSelectionPending = true;
                }
            }
        }
    }
}

// PC 0x006A44D0
BOOL CCCreature::IsStealthedHostile(unsigned int a_nTarget) const
{
    return m_nStealthMode != 0 && IsHostileTo(a_nTarget);
}

// PC 0x006A51C0
bool CCCreature::GetOverrideTree(ECBase::ECString& a_sTree) const
{
    bool bResult = false;
    if (m_pAppearance != NULL)
    {
        a_sTree = g_AppearanceCache.GetAppearance(m_pAppearance->m_nAppearanceType)->m_sOverrideTree;
        bResult = a_sTree != ECBase::ECString::s_sEmptyString;
    }
    return bResult;
}

// PC 0x006A5200
bool CCCreature::ShouldUpdate(float& a_fDeltaTime)
{
    UpdateAlwaysUpdate();
    if (m_fSelectionTimer < 0.0f)
    {
        m_fSelectionTimer = a_fDeltaTime;
    }
    else
    {
        m_fSelectionTimer += a_fDeltaTime;
        if (!m_bSelectionPending && !m_attrIsInParty.GetValue() && s_bThrottleUpdates)
        {
            float fInterval = 0.5f;
            int nLevelOfDetail = GetAnimationLevelOfDetail();
            if (nLevelOfDetail == 0)
            {
                fInterval = 0.1f;
            }
            else if (nLevelOfDetail == 2)
            {
                fInterval = 0.2f;
            }
            if (m_fSelectionTimer < fInterval)
            {
                return false;
            }
        }
    }
    a_fDeltaTime = m_fSelectionTimer;
    m_fSelectionTimer = 0.0f;
    return true;
}

// PC 0x006A53D0
void CCCreature::ClearPositionUpdate()
{
    CCObject::ClearPositionUpdate();
    RefreshLookAt();
}

// PC 0x006A5AD0
bool CCCreature::GetBodyFallSoundParameters(SoundEventParameters& a_Parameters) const
{
    a_Parameters.m_nType = SOUND_PARAMETER_TYPE_BODY_FALL;
    a_Parameters.m_nKey = m_nSoundMonsterSize;
    a_Parameters.m_nValue = GetGroundSoundMaterial();
    a_Parameters.m_nExtraValue = m_nArmorSoundType;
    return true;
}

// PC 0x006A5B00
bool CCCreature::GetCastImpactSoundParameters(AnimationEvent* a_pEvent, SoundEventParameters& a_Parameters)
{
    if (IsPlayHitEvent(a_pEvent))
    {
        int nValue = 0;
        CommandEventData* pCommand = GetCommandData();
        if (pCommand != NULL)
        {
            unsigned int nTarget = pCommand->m_nTarget;
            if (m_idSelf.GetValue() == nTarget)
            {
                return true;
            }
            CCCreature* pTarget = g_pAppManager->GetCreatureById(nTarget);
            if (pTarget != NULL)
            {
                nValue = pTarget->m_nArmorSoundType;
            }
        }
        a_Parameters.m_nType = SOUND_PARAMETER_TYPE_IMPACT;
        a_Parameters.m_nKey = SOUND_IMPACT_CREATURE;
        a_Parameters.m_nValue = nValue;
        a_Parameters.m_nExtraValue = GetWeaponSoundMaterial(a_pEvent, NULL);
    }
    return true;
}

// PC 0x006A5B70
bool CCCreature::HandleWeaponBlockedEvent(AnimationEvent* pEvent)
{
    if (CombatController::HasCombatDetail(this))
    {
        VisualEffectParameters Parameters;
        Parameters.m_nModel = VFX_SPARKS_IMPACT;
        Parameters.m_nTargetId = GetId();
        CCVisualEffectsManager::GetInstance()->HandleNewVFX(&Parameters, -1, 0, 0, 0, 0);
    }
    return true;
}

// PC 0x006A5C10
bool CCCreature::HandleDecapitateEvent(AnimationEvent* pEvent)
{
    if (CanBleed())
    {
        VisualEffectParameters Parameters;
        Parameters.m_nModel = VFX_BLOOD_DECAPITATION;
        Parameters.m_nTargetId = GetId();
        return CCVisualEffectsManager::GetInstance()->HandleNewVFX(&Parameters, -1, 0, 0, 0, 0) != -1;
    }
    return true;
}

// PC 0x006A5F40
void CCCreature::SetControllable(bool a_bControllable)
{
    m_bSelectable = a_bControllable;
    if (!a_bControllable)
    {
        CCParty* pParty = GetParty();
        if (pParty != NULL)
        {
            pParty->RemoveFromSelection(GetId());
            if (g_pAppManager == NULL || g_pAppManager->GetPlayerCreatureId() == INVALID_OBJECT_ID)
            {
                pParty->SelectFirstAvailableMember();
            }
        }
    }
}

// PC 0x006A5F90
void CCCreature::SetGroundRingVfx(int a_nVfxType, bool a_bForce)
{
    if (m_nGroundRingVfxType != a_nVfxType || a_bForce)
    {
        if (m_nGroundRingVfx != -1)
        {
            CCVisualEffectsManager::GetInstance()->RemoveEffect(m_nGroundRingVfx, 0);
            m_nGroundRingVfxType = 0;
            m_nGroundRingVfx = -1;
        }
        if (a_nVfxType != 0)
        {
            VisualEffectParameters Parameters;
            Parameters.m_nModel = a_nVfxType;
            Parameters.m_nTargetId = GetId();
            m_nGroundRingVfx = CCVisualEffectsManager::GetInstance()->HandleNewVFX(&Parameters, -1, 0, 0, 0, 0);
            if (m_nGroundRingVfx == -1)
            {
                EC_LOG(EC::LogType_Error, L"Failed to set Ground ring VFX");
            }
        }
        m_nGroundRingVfxType = a_nVfxType;
    }
}

// PC 0x006A6080
void CCCreature::HandleAttackImpact(AnimationEvent* pEvent, AttackImpactData* a_pImpact)
{
    if (pEvent == NULL || a_pImpact == NULL || a_pImpact->m_nAttackResult == COMBAT_RESULT_INVALID)
    {
        return;
    }
    unsigned int nId = GetId();
    CScriptEvent* pScriptEvent = new CScriptEvent();
    pScriptEvent->m_nEventType = EVENT_TYPE_ATTACK_IMPACT;
    pScriptEvent->m_nCaller = nId;
    pScriptEvent->SetObjectID(0, nId);
    pScriptEvent->SetObjectID(1, a_pImpact->m_nTargetId);
    pScriptEvent->m_nTarget = a_pImpact->m_nTargetId;
    pScriptEvent->SetInteger(0, a_pImpact->m_nAttackResult);
    pScriptEvent->SetInteger(1, a_pImpact->m_nHand);
    g_pAppManager->m_pServerAIMaster->AddEventDeltaTime(0, 0, GetId(), GetId(), EVENT_TYPE_SCRIPT, pScriptEvent);
    if (a_pImpact->m_nAttackResult == COMBAT_RESULT_INVALID || a_pImpact->m_nAttackResult == COMBAT_RESULT_MISS)
    {
        return;
    }
    CCItem* pWeapon = m_attrEquipment.GetValue()->GetItemInSlot(INVENTORY_SLOT_BITE);
    if (pWeapon == NULL)
    {
        bool bRightHand = IsRightHandEvent(pEvent);
        pWeapon = m_attrEquipment.GetValue()->GetItemInSlot(bRightHand ? INVENTORY_SLOT_MAIN : INVENTORY_SLOT_OFFHAND);
    }
    if (pWeapon != NULL)
    {
        pWeapon->HandleImpact(a_pImpact, GetId());
    }
    CCCreature* pTarget = g_pAppManager->GetCreatureById(a_pImpact->m_nTargetId);
    if (pTarget != NULL)
    {
        CCItem* pArmor = pTarget->m_attrEquipment.GetValue()->GetItemInSlot(INVENTORY_SLOT_CHEST);
        if (pArmor != NULL)
        {
            pArmor->HandleImpact(a_pImpact, a_pImpact->m_nTargetId);
        }
    }
}

// PC 0x006A6230
void CCCreature::HandleAttackImpactEvent(AnimationEvent* pEvent)
{
    bool bMainHand = true;
    if (pEvent != NULL)
    {
        ECBase::ECString sParameter(pEvent->m_szParameter);
        if (sParameter.Find(L"Left") != -1)
        {
            bMainHand = false;
        }
    }
    if (bMainHand)
    {
        HandleAttackImpact(pEvent, GetMainHandAttackImpact());
    }
    else
    {
        HandleAttackImpact(pEvent, GetOffHandAttackImpact());
    }
}

// PC 0x006A6400
CCItem* CCCreature::FindAbilityItem(int a_nAbility, const ECBase::ECString& a_sSourceTag, bool a_bEquippedOnly)
{
    CCItem* pItem = NULL;
    CCItem* pFirstMatch = NULL;
    Backpack* pBackpack = m_attrInventory.GetValue()->m_attrBackpack.GetValue();
    unsigned int nSize = pBackpack->GetSize();
    for (unsigned int i = 0; i < nSize; i++)
    {
        pItem = pBackpack->GetItemAt(i);
        if (pItem != NULL && pItem->m_attrAbilityID.GetValue() == a_nAbility)
        {
            if (a_sSourceTag.IsEmpty() || pItem->m_sTag.CompareNoCase(a_sSourceTag))
            {
                return pItem;
            }
            if (pFirstMatch == NULL)
            {
                pFirstMatch = pItem;
            }
        }
    }
    pItem = pFirstMatch;
    if (!a_bEquippedOnly && pItem != NULL)
    {
        return pItem;
    }
    return NULL;
}

// PC 0x006A73E0
bool CCCreature::HandleMessage(const DisplayFloatyMessage& a_Message)
{
    CCParty* pParty = g_pAppManager->GetParty();
    if (pParty == NULL)
    {
        return false;
    }
    bool bPartyMember = pParty->IsMember(GetId()) == 1;
    int nFloatyType = a_Message.m_nFloatyType;
    if (nFloatyType == FLOATY_MESSAGE_TYPE_DAMAGE || nFloatyType == FLOATY_MESSAGE_TYPE_CRITICAL_DAMAGE)
    {
        CClientOptions* pOptions = g_pClientOptions;
        if ((bPartyMember && pOptions->m_attrShowPartyDamageNumbers.GetValue()) ||
            (m_attrIsHostile.GetValue() && pOptions->m_attrShowHostileDamageNumbers.GetValue()))
        {
            FloatyManager::GetInstance()->DisplayFloatyMessage(this, a_Message.m_sText, nFloatyType, a_Message.m_nColour, a_Message.m_fDuration);
        }
        return true;
    }
    FloatyManager::GetInstance()->DisplayFloatyMessage(this, a_Message.m_sText, nFloatyType, a_Message.m_nColour, a_Message.m_fDuration);
    return true;
}

// PC 0x006A7D30
bool CCCreature::IsPlayerCreature() const
{
    if (m_idSelf.GetValue() == g_pAppManager->GetPlayerCreatureId())
    {
        return true;
    }
    return false;
}

// PC 0x006A7D50
void CCCreature::SetRacialType(int a_nRacialType)
{
    if (m_attrStats.GetValue() != NULL)
    {
        m_attrStats.GetValue()->SetRace(a_nRacialType);
    }
    if (m_pAppearance != NULL)
    {
        m_pAppearance->SetRacialType(a_nRacialType);
    }
}

// PC 0x006A7D90
int CCCreature::GetRacialType() const
{
    if (m_attrStats.GetValue() != NULL)
    {
        return m_attrStats.GetValue()->GetRace();
    }
    if (m_pAppearance != NULL)
    {
        return m_pAppearance->m_nRacialType;
    }
    return -1;
}

// PC 0x006A7DD0
void CCCreature::SetCurrentHealth(int nHealth, bool bNotify)
{
    if (m_attrStats.GetValue() != NULL)
    {
        m_attrStats.Get()->SetCurrentValue(PROPERTY_DEPLETABLE_HEALTH, (float)nHealth, bNotify);
    }
}

// PC 0x006A8680
float CCCreature::GetWeaponAttackRating(BOOL a_bRightHandWeapon)
{
    float fAttackRating = 0.0f;
    unsigned int oidMainHand;
    unsigned int oidOffHand;
    GetEquippedWeaponIds(oidMainHand, oidOffHand);
    CCItem* pWeapon;
    if (a_bRightHandWeapon == TRUE)
    {
        pWeapon = g_pAppManager->GetItemById(oidMainHand);
    }
    else
    {
        pWeapon = g_pAppManager->GetItemById(oidOffHand);
    }
    if (pWeapon != NULL)
    {
        g_pRules->Get2DAFloat(TWODA_BASEITEMS, pWeapon->m_nBaseItem, TWODA_COLUMN_COMBAT_RATING, fAttackRating);
    }
    return fAttackRating;
}

// PC 0x006A86F0
int CCCreature::GetWeaponBaseDamage(BOOL a_bRightHandWeapon)
{
    int nBaseDamage = 0;
    unsigned int oidMainHand;
    unsigned int oidOffHand;
    GetEquippedWeaponIds(oidMainHand, oidOffHand);
    CCItem* pWeapon;
    if (a_bRightHandWeapon == TRUE)
    {
        pWeapon = g_pAppManager->GetItemById(oidMainHand);
    }
    else
    {
        pWeapon = g_pAppManager->GetItemById(oidOffHand);
    }
    if (pWeapon != NULL)
    {
        unsigned short nBaseItem = pWeapon->m_nBaseItem;
        if (!g_pRules->Get2DAInteger(TWODA_BASEITEMS, nBaseItem, TWODA_COLUMN_BASE_DAMAGE, nBaseDamage))
        {
            return 0;
        }
    }
    return nBaseDamage;
}

// PC 0x006A8770
float CCCreature::GetWeaponStrengthModifier(BOOL a_bRightHandWeapon)
{
    float fStrengthModifier = 0.0f;
    unsigned int oidMainHand;
    unsigned int oidOffHand;
    GetEquippedWeaponIds(oidMainHand, oidOffHand);
    CCItem* pWeapon;
    if (a_bRightHandWeapon == TRUE)
    {
        pWeapon = g_pAppManager->GetItemById(oidMainHand);
    }
    else
    {
        pWeapon = g_pAppManager->GetItemById(oidOffHand);
    }
    if (pWeapon != NULL)
    {
        unsigned short nBaseItem = pWeapon->m_nBaseItem;
        if (!g_pRules->Get2DAFloat(TWODA_BASEITEMS, nBaseItem, TWODA_COLUMN_STRENGTH_MODIFIER, fStrengthModifier))
        {
            return 0.0f;
        }
    }
    return fStrengthModifier;
}

// PC 0x006A8A40
void CCCreature::RevokeItemAbility(int a_nAbility, const ECBase::ECString& a_sSourceTag, bool a_bKeep)
{
    m_attrStats.GetValue()->RemoveAbility(a_nAbility, ABILITY_TYPE_ITEM, &a_sSourceTag, a_bKeep ? ABILITY_REMOVE_FROM_PLAYER_STATS : ABILITY_REMOVE_FROM_ALL);
}

// PC 0x006A8A70
void CCCreature::GrantItemAbility(int a_nAbility, CCItem* a_pItem)
{
    m_attrStats.GetValue()->AddAbility(a_nAbility, ABILITY_TYPE_ITEM, a_pItem->GetId());
}

// PC 0x006A8AA0
bool CCCreature::HasTurnAttacks() const
{
    return g_AppearanceCache.GetAppearance(m_pAppearance->m_nAppearanceType)->m_bHasTurnAttacks;
}

// PC 0x006A8FA0
void CCCreature::SwitchWeaponSet(int a_nWeaponSet)
{
    Equipment* pEquipment = m_attrEquipment.Get();
    if (a_nWeaponSet == -1)
    {
        a_nWeaponSet = (pEquipment->GetActiveWeaponSet() + 1) % pEquipment->GetWeaponSetCount();
    }
    if ((unsigned int)a_nWeaponSet < pEquipment->GetWeaponSetCount())
    {
        pEquipment->SetActiveWeaponSet(a_nWeaponSet);
        SetAnimationRoom();
    }
}

// PC 0x006A9030
void CCCreature::CreateTactics()
{
    if (m_attrTactics.GetValue() == NULL)
    {
        m_attrTactics.Set(new PartyTactics(GetId()));
        m_attrTactics.Get()->RegisterType();
    }
}

// PC 0x006A90D0
bool CCCreature::HasDroppableItems()
{
    if (m_attrInventory.GetValue()->m_attrMoney.GetValue()->m_attrTotal.GetValue() > 0)
    {
        return true;
    }
    if (m_attrEquipment.GetValue()->CountItemsIf(IsDroppable) > 0)
    {
        return true;
    }
    if (m_attrInventory.GetValue()->CountItemsIf(IsDroppable) > 0)
    {
        return true;
    }
    return false;
}

// PC 0x006A9390
void CCCreature::InteractWithObject(unsigned int a_oidTarget, bool a_bInitiator, int a_nInteractionId, int a_nPose, int a_nLoops, bool a_bPlayExit, bool a_bSkipReposition)
{
    m_nInteractionId = a_nInteractionId;
    m_nInteractionPose = a_nPose;
    m_nInteractionLoops = a_nLoops;
    m_bInteractionPlayExit = a_bPlayExit;
    if (GetCurrentCommandType() != COMMAND_TYPE_INTERACT)
    {
        AddInteractCommand(a_oidTarget, a_bInitiator, a_bSkipReposition);
    }
}

// PC 0x006A9460
void CCCreature::DestroyVisualEffects()
{
    SetGroundRing(0, false);
    CCObject::DestroyVisualEffects();
}

// PC 0x006A96C0
CCreatureAttribute::CCreatureAttribute()
    : m_attrBase(0.0f)
    , m_attrCurrent(0.0f)
    , m_attrTotal(0.0f)
    , m_attrModifier(0.0f)
{
    RegisterMember(L"Base", &m_attrBase);
    RegisterMember(L"Current", &m_attrCurrent);
    RegisterMember(L"Total", &m_attrTotal);
    RegisterMember(L"Modifier", &m_attrModifier);
}

// PC 0x006A9930
CCreatureAttribute::~CCreatureAttribute()
{
}

// PC 0x006A99F0
EffectGUIInfo::EffectGUIInfo()
    : m_attrAbilityID(0)
    , m_attrRemainingPercent(0.0f)
    , m_attrRemainingTime(0)
    , m_attrIsConsideredHostile(false)
{
    RegisterMember(L"AbilityID", &m_attrAbilityID);
    RegisterMember(L"RemainingPercent", &m_attrRemainingPercent);
    RegisterMember(L"RemainingTime", &m_attrRemainingTime);
    RegisterMember(L"IsConsideredHostile", &m_attrIsConsideredHostile);
}

// PC 0x006A9C60
EffectGUIInfo::~EffectGUIInfo()
{
}

// PC 0x006A9D20
ClassRank::ClassRank()
    : m_attrClassID(0)
    , m_attrRank(0)
{
    RegisterMember(L"ClassID", &m_attrClassID);
    RegisterMember(L"Rank", &m_attrRank);
}

// PC 0x006AA890
void CCCreature::SetInteractive(bool bInteractive)
{
    if (bInteractive != m_bInteractive)
    {
        CCObject::SetInteractive(bInteractive);
        if (!bInteractive)
        {
            m_bSelectionPending = false;
            m_fSelectionTimer = 0.0f;
        }
        else
        {
            m_fSelectionTimer = -1.0f;
        }
        UpdateVisibility();
        UpdateFloatyPosition();
        SetEquipmentEffectsActive(bInteractive);
        RefreshMovementEnabled();
        m_MovementController.SetActive(bInteractive);
    }
}

// PC 0x006AAE00
void CCCreature::SetTargeted(bool a_bTargeted)
{
    m_bTargeted = a_bTargeted;
    UpdateGroundRing(false);
}

// PC 0x006AB040
void CCCreature::HandleAttackImpactReactionEvent(AnimationEvent* pEvent)
{
    bool bMainHand = true;
    if (pEvent != NULL)
    {
        ECBase::ECString sParameter(pEvent->m_szParameter);
        if (sParameter.Find(L"Left") != -1)
        {
            bMainHand = false;
        }
    }
    if (bMainHand)
    {
        HandleAttackImpactReaction(pEvent, GetMainHandAttackImpact());
    }
    else
    {
        HandleAttackImpactReaction(pEvent, GetOffHandAttackImpact());
    }
}

// PC 0x006AB380
bool CCCreature::HandleMessage(const SwitchWeaponSetMessage& a_Message)
{
    int nCommandType = GetCurrentCommandType();
    if (nCommandType == COMMAND_TYPE_ATTACK || nCommandType == COMMAND_TYPE_USE_ABILITY)
    {
        ClearAllCommands(true, false);
    }
    SwitchWeaponSet(-1);
    m_attrStats.GetValue()->UpdateModifiers();
    return true;
}

// PC 0x006AB3C0
bool CCCreature::HandleMessage(const SwitchWeaponSetNowMessage& a_Message)
{
    return HandleMessage(SwitchWeaponSetMessage());
}

// PC 0x006AB4B0
int CCCreature::GetCurrentHealth() const
{
    if (m_attrStats.GetValue() != NULL)
    {
        return (int)m_attrStats.GetValue()->m_Properties.GetCurrentValue(PROPERTY_DEPLETABLE_HEALTH);
    }
    return 0;
}

// PC 0x006AB530
int CCCreature::GetMaxHealth() const
{
    if (m_attrStats.GetValue() != NULL)
    {
        return (int)m_attrStats.GetValue()->m_Properties.GetTotalValue(PROPERTY_DEPLETABLE_HEALTH);
    }
    return 0;
}

// PC 0x006AB5B0
void CCCreature::ForceCurrentHealth(int nHealth)
{
    if (m_attrStats.GetValue() != NULL)
    {
        float fHealth = (float)nHealth;
        m_attrStats.Get()->m_Properties.SetCurrentValue(PROPERTY_DEPLETABLE_HEALTH, fHealth);
    }
}

// PC 0x006AD130
void CCCreature::SetImmortal(BOOL bImmortal)
{
    m_bImmortal = bImmortal;
    m_attrStats.GetValue()->m_Properties.SetMinimumValue(PROPERTY_DEPLETABLE_HEALTH, bImmortal ? 1.0f : 0.0f);
}

// PC 0x006AD1A0
void CCCreature::SetPlot(bool bPlot)
{
    m_bPlot = bPlot;
    int nPlot = bPlot;
    m_attrStats.GetValue()->m_Properties.SetOption(PROPERTY_DEPLETABLE_HEALTH, PROPERTY_OPTION_PLOT, nPlot);
}

// PC 0x006AE0A0
void CCCreature::SetCombatState(int a_nCombatState)
{
    if (m_pCombatController->m_nCombatState != a_nCombatState)
    {
        m_pCombatController->m_nCombatState = a_nCombatState;
        if (a_nCombatState == COMBAT_STATE_COMBAT)
        {
            OnEnterCombat();
        }
        else
        {
            OnExitCombat();
        }
        UpdateVisibility();
        m_attrInCombat.Set(a_nCombatState == COMBAT_STATE_COMBAT);
    }
}

// PC 0x006B0980
bool CCCreature::HandleMessage(const ShowAbilityHeaderMessage& a_Message)
{
    if (a_Message.m_nAbilityType == ABILITY_TYPE_SKILL)
    {
        ShortAttribute attrHeader(a_Message.m_nHeader);
        m_attrMinimizedSkillHeaders.Get().Remove(attrHeader);
    }
    else
    {
        ShortAttribute attrHeader(a_Message.m_nHeader);
        m_attrMinimizedTalentHeaders.Get().Remove(attrHeader);
    }
    return true;
}

// PC 0x006B3690
void CCCreature::EndEffectUpdate()
{
    GetLookAtController()->Disable();
    UpdateWalkmeshPosition();
    UpdateCollision(-1.0f, -1.0f);
    UpdateVisibility();
}

// PC 0x006B7590
bool CCCreature::HandleMessage(const PlaySoundSetEntryMessage& a_Message)
{
    PlaySoundSetEntry(a_Message.m_nEntry, 1.0f, false);
    return true;
}

// PC 0x006B75B0
bool CCCreature::HandleMessage(const HideAbilityHeaderMessage& a_Message)
{
    if (a_Message.m_nAbilityType == ABILITY_TYPE_SKILL)
    {
        ShortAttribute attrHeader(a_Message.m_nHeader);
        ECBase::ECDynArray<ShortAttribute>& aHeaders = m_attrMinimizedSkillHeaders.Get();
        if (aHeaders.Find(attrHeader) == -1)
        {
            aHeaders.Add(attrHeader);
        }
    }
    else
    {
        ShortAttribute attrHeader(a_Message.m_nHeader);
        ECBase::ECDynArray<ShortAttribute>& aHeaders = m_attrMinimizedTalentHeaders.Get();
        if (aHeaders.Find(attrHeader) == -1)
        {
            aHeaders.Add(attrHeader);
        }
    }
    return true;
}

// PC 0x006B8450
void CCCreature::SetGroupId(int nGroupId)
{
    int nOldGroupId = m_nGroupId;
    if (nOldGroupId != nGroupId)
    {
        m_nGroupId = nGroupId;
        OnGroupIdChanged(nOldGroupId, nGroupId);
    }
}


// PC 0x006B8D20
void CCCreature::ClearPerceptionList()
{
    m_setPerceptionList.clear();
    m_aPerceptionList.SetSize(0);
}

// PC 0x006BA790
void CCCreature::EnableMovement(bool bEnable)
{
    SetMovementEnabled(bEnable);
}

// PC 0x006BA800
Inventory* CCCreature::GetInventory()
{
    return m_attrInventory.Get();
}

// PC 0x006BA810
bool CCCreature::IsTargetableFlagSet() const
{
    return (m_bTargetable && m_nStealthMode == 0) || m_attrIsInParty.GetValue();
}

// PC 0x006BA870
void CCCreature::ClearAnimatePosition()
{
    if (m_bAnimatePosition)
    {
        m_bAnimatePosition = false;
        UpdateMovementController(false);
    }
}

// PC 0x006BE480
bool CCCreature::HandleMessage(const SetSoundSetMessage& a_Message)
{
    LoadSoundSet(a_Message.m_sSoundSet, false);
    m_sSoundSet = a_Message.m_sSoundSet;
    return true;
}
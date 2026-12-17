///////////////////////////////////////////////////////////////////////////////
//  ccreature.cpp
//
//  The creatures of the game world.
///////////////////////////////////////////////////////////////////////////////

#include <math.h>
#include "CCreature.h"
#include "cgameeffect.h"
#include "creplayanimstate.h"

#define AMBIENT_SOUND_CLAP      0
#define AMBIENT_SOUND_MUSKET    1
#define AMBIENT_SOUND_DOG       2
#include "canimbase.h"
#include "ccreatureappearance.h"
#include "ccombatai.h"
#include "ccombatdamage.h"
#include "ctrigger.h"
#include "../Aurora/aurora.h"
#include "../Aurora/aurmodel.h"
#include "../Aurora/auremitter.h"
#include "ccombatanimation.h"
#include "cappbase.h"
#include "ccampaign.h"
#include "cprojectile.h"
#include "crules.h"
#include "cfloatymanager.h"
#include "cguimanager.h"
#include "worldtimer.h"
#include "cplayercreature.h"
#include "cgameoptions.h"
#include "cstyledescriptor.h"
#include "ccrusteffect.h"

// PC 0x004B6140
BOOL CCreature::EnumWeapHooks(CAurPart* pPart)
{
    return strncmp("WeapHook", pPart->Name(), 8) == 0;
}

// PC 0x004B6200
void WeaponHitGroundEvent(CAurObject* pObject, char* szEvent, void* pUserData, void* pEventData)
{
    ((CCreature*)pUserData)->m_cSoundSource.PlayOneShotCue("SND_wpn_gnd", -1);
}

// PC 0x004B6270
void SoundSetEvent(CAurObject* pObject, char* szEvent, void* pUserData, void* pEventData)
{
    CGameObject* pGameObject = (CGameObject*)pUserData;

    int nEvent = (int)pEventData;
    if (nEvent == 0)
    {
        pGameObject->SoundSource_PlaySoundSet(SOUNDSET_ENTRY_BATTLECRY);
    }
    else if (nEvent == 1)
    {
        pGameObject->SoundSource_PlaySoundSet(SOUNDSET_ENTRY_FIRE);
    }
    else if (nEvent == 2)
    {
        pGameObject->SoundSource_PlaySoundSet(SOUNDSET_ENTRY_VICTORY);
    }
    else if (nEvent == 3)
    {
        pGameObject->SoundSource_PlaySoundSet(SOUNDSET_ENTRY_EVADE);
    }
}

// PC 0x004B62F0
void AmbientSoundEvent(CAurObject* pObject, char* szEvent, void* pUserData, void* pEventData)
{
    CCreature* pCreature = (CCreature*)pUserData;

    int nSound = (int)pEventData;
    if (nSound == AMBIENT_SOUND_CLAP)
    {
        pCreature->m_cSoundSource.PlayOneShotCue("amb_clap", -1);
    }
    else if (nSound == AMBIENT_SOUND_MUSKET)
    {
        pCreature->m_cSoundSource.PlayOneShotCue("pl_musket_fire", -1);
    }
    else if (nSound == AMBIENT_SOUND_DOG)
    {
        pCreature->m_cSoundSource.PlayOneShotCue("dog", -1);
    }
}

// PC 0x004B63C0
void JumpSoundEvent(CAurObject* pObject, char* szEvent, void* pUserData, void* pEventData)
{
    ((CGameObject*)pUserData)->SoundSource_PlayOneShotCue("genconcutscene", -1);
}

// PC 0x004B6460
void CCreature::SetId(const CObjectId& oidSelf)
{
    CGameObject::SetId(oidSelf);

    m_cFocus.SetOwner(oidSelf);
}

// PC 0x004B6490
void CCreature::DeleteReplayModelAnimState()
{
    if (m_pReplayModelAnimState)
    {
        delete[] m_pReplayModelAnimState->m_cBase.m_pAnims;
        delete[] m_pReplayModelAnimState->m_cHead.m_pAnims;
        delete[] m_pReplayModelAnimState->m_cWeapon.m_pAnims;
        delete m_pReplayModelAnimState;
        m_pReplayModelAnimState = NULL;
    }
}

// PC 0x004B64E0
void CCreature::Init()
{
    CGameObject::Init();

    m_vIlluminationColor = Vector(0.0f, 0.0f, 0.0f);
    m_pHeadModelPartIllumination = NULL;
    m_pBodyModelPartIllumination = NULL;
    m_fIlluminationDuration = 0.0f;

    AurPostString("Setting Min Health", 6, 6, 3.0f);
    m_nMinimumHealth = 0;

    m_nAppearance = -1;
    m_nHeadType = -1;
    ClearBit(GAMEOBJECT_BIT_UNTARGETABLE);

    m_nCombatModeState = 0;
    m_nCombatModeTarget = 0;
    m_nCombatModeTimer = 0;
    m_nCombatModeRound = 0;
    m_fChiModeTime = 0.0f;
    m_bChiModeAllowed = TRUE;
    m_nTemporaryStyle = 0;

    m_pAnimBase = NULL;
    m_pAppearance = NULL;
    m_nAnimModFlags = 0;
    m_nAnimGroupsToggled = 0;
    m_nPauseType = 1;
    m_fAnimModTimer = 1000000.0f;
    m_fAnimModTime = 0.0f;

    m_fAnimationSpeedTarget = 0.0f;
    m_fAnimationSpeedRate = 0.0f;
    m_fAnimationSpeed = 0.0f;
    m_nLastDamageTaken = 0;
    m_fDamageScale = 1.0f;
    m_nAlignment = 127;
    m_nRoom = GAMEOBJECT_ROOM_UNKNOWN;
    m_fTimeFactor = 1.0f;

    m_pCombatAI = new CCombatAI();
    m_pKnockbackInfo = new CKnockbackInfo(this);
    m_pCollision = new CCreatureCollision(this);

    m_nCurrentStyleIndex = -1;
    m_nResistanceFlags = 0;
    m_bCombatCallbacks = FALSE;
    m_nCombatState = 0;
    m_nCombatRound = 0;
    m_fPersonalSpace = 0.5f;
    m_nPowerUpCount = 0;
    m_bCombatRemoved = FALSE;

    m_cTargetingSystem.Init(this);

    ClearBit(GAMEOBJECT_BIT_SCRIPTED_ANIMATION);
    m_bLipSyncing = FALSE;
    m_pCombatAnimation = NULL;
    m_fStateTimer = 0.0f;
    m_fStateTime = 0.0f;
    m_bCombatAITargetted = FALSE;
    m_bIsHenchman = FALSE;
    m_bSelectedHenchman = FALSE;
    m_nHenchmanState = 0;
    m_bIlluminated = FALSE;
    m_bHexGridValid = TRUE;
    m_oidLastCombatTarget = CObjectId::INVALID_OID;
}

// PC 0x004B6730
void CCreature::SetOrientationFar(const Vector& vOrientation)
{
    Vector vOrient = normalize(vOrientation);
    m_cPositional.SetOrientation(vOrient);

    if (m_pAnimBase)
    {
        m_pAnimBase->SetOrientationFar(vOrient);
    }

    m_vDesiredOrientation = m_cPositional.m_vOrientation;
    m_vTargetOrientation = m_cPositional.m_vOrientation;
}

// PC 0x004B67C0
void CCreature::DeregisterCombatCallbacks()
{
    Gob* pModel = GetAnimBase()->GetModel(ANIMBASE_MODEL_BODY);

    if (m_pCombatAnimationCallBack && m_bCombatCallbacks)
    {
        pModel->DeregisterStringCallback(m_pCombatAnimationCallBack);
    }
    m_bCombatCallbacks = FALSE;
    if (m_pCombatSpellAnimationCallBack)
    {
        pModel->DeregisterStringCallback(m_pCombatSpellAnimationCallBack);
    }
    if (m_pCombatCollisionActivationCallBack)
    {
        pModel->DeregisterStringCallback(m_pCombatCollisionActivationCallBack);
    }
    if (m_pCombatCollisionDeactivationCallBack)
    {
        pModel->DeregisterStringCallback(m_pCombatCollisionDeactivationCallBack);
    }
    if (m_pSlamCallBack)
    {
        pModel->DeregisterStringCallback(m_pSlamCallBack);
    }
    if (m_pSlamVFXCallBack)
    {
        pModel->DeregisterStringCallback(m_pSlamVFXCallBack);
    }
}

// PC 0x004B6880
unsigned long CCreature::GetAnimGroupsBlocked()
{
    return m_nAnimGroupsToggled ^ m_pAppearance->m_nAnimGroupsBlocked;
}

// PC 0x004B6890
void CCreature::CreateStaticCResObject()
{
    m_pStaticCResObject = g_pExoResMan->GetResObject(m_cResRef, RESTYPE_CRE);
    if (!m_pStaticCResObject)
    {
        m_pStaticCResObject = new CResCreature();
        strncpy(((CResCreature*)m_pStaticCResObject)->m_szFileType, "CRE ", 4);
        g_pExoResMan->SetResObject(m_cResRef, RESTYPE_CRE, m_pStaticCResObject);
    }
    m_pStaticCResObject->Demand();
}

// PC 0x004B6A00
void CCreature::Hilite()
{
    m_bHilited = TRUE;

    if (!GetCGameObject_VisualEffects()->HasVisualEffectApplied(VFX_SELECTED_AIOPPONENT))
    {
        GetCGameObject_VisualEffects()->Create(VFX_SELECTED_AIOPPONENT, FALSE, EFFECT_LOD_NEVER, 0, 0, -1, "HeadBone", "Root", Vector(0.0f, 0.0f, 1.0f));
    }
}

// PC 0x004B6AE0
void CCreature::Unhilite()
{
    m_bHilited = FALSE;
    GetCGameObject_VisualEffects()->Destroy(VFX_SELECTED_AIOPPONENT);
}

// PC 0x004B6B00
int CCreature::GetStatBase(int nStat)
{
    int nValue = 0;

    switch (nStat)
    {
        case STAT_HEALTH:
            nValue = GetHealthBase();
            break;
        case STAT_CHI:
            nValue = GetChiBase();
            break;
        case STAT_FOCUS:
            nValue = GetFocusBase();
            break;
        case STAT_DRUNK:
            nValue = GetDrunkBase();
            break;
    }

    return nValue;
}

// PC 0x004B6B50
int CCreature::GetStat(int nStat)
{
    int nValue = 0;

    switch (nStat)
    {
    case STAT_HEALTH:
        return (int)m_fHealth;
    case STAT_CHI:
        return (int)m_fChi;
    case STAT_FOCUS:
        return (int)m_cFocus.m_fStatCur;
    case STAT_DRUNK:
        nValue = (int)m_fDrunk;
        break;
    }

    return nValue;
}

// PC 0x004B6C20
BOOL CCreature::IsStatChangeAllowed()
{
    return !m_pTriggerList->IsInCombatAreaCutsceneMode(TRUE);
}

// PC 0x004B6C40
void CCreature::CombatAnimationCallBack(CAurObject* pObject, char* szEvent, void* pUserData, void* pEventData)
{
    CCreature* pCreature = (CCreature*)pUserData;

    if (pCreature->m_pCombatAnimation &&
        strncmp(szEvent, "done", 4) == 0 &&
        strncmp(szEvent + 4, "dead", 4) != 0 &&
        strncmp(szEvent + strlen(szEvent) - 5, "ready", 5) != 0 &&
        strncmp(szEvent + strlen(szEvent) - 5, "pause", 5) != 0)
    {
        if (strncmp(szEvent + strlen(szEvent) - 4, "tran", 4) == 0)
        {
            pCreature->m_pCombatAnimation->NotifyAnimationDone(szEvent, TRUE);
        }
        else
        {
            pCreature->m_pCombatAnimation->NotifyAnimationDone(szEvent, FALSE);
        }
    }
}

// PC 0x004B6D20
void CCreature::RemoveDyingEffect()
{
    CGameEffect* pEffect = m_cEffects.FindEffect(EFFECT_TYPE_DYING, -1);
    if (pEffect)
    {
        m_cEffects.RemoveEffect(pEffect);
    }
}

// PC 0x004B6D40
void CCreature::RemoveDeathEffect()
{
    CGameEffect* pEffect = m_cEffects.FindEffect(EFFECT_TYPE_DEATH, -1);
    if (pEffect)
    {
        m_cEffects.RemoveEffect(pEffect);
    }
}

// PC 0x004B72A0
int CCreature::SetAnimation(unsigned short nAnimation, float fSpeed, int bLoop, float fBlend, CAnimation* pAnimation)
{
    if (!m_bEnableOrientationChange)
    {
        return TRUE;
    }

    ClearBit(GAMEOBJECT_BIT_SCRIPTED_ANIMATION);
    return m_cAnimationController.SetAnimation(nAnimation, fSpeed, bLoop, fBlend, pAnimation);
}

// PC 0x004B74B0
BOOL CCreature::IsLarge()
{
    int bLarge = FALSE;
    CExoString sColumn("LargeCreature");
    g_pRules->m_p2DArrays->Get2DA(TWODA_APPEARANCE)->GetINTEntry(GetAppearanceType(), sColumn, &bLarge);
    return bLarge;
}

// PC 0x004B7570
void CCreature::SetTimeFactorOverall(float fFactor)
{
    m_fTimeFactor = fFactor * m_fTimeFactor;
    float fTimeFactor = m_fTimeFactor;
    m_cAI.m_fTimeFactor = fTimeFactor;

    if (!GetAnimBase())
    {
        return;
    }

    Gob* pBody = GetAnimBase()->GetModel(ANIMBASE_MODEL_BODY);
    Gob* pHead = GetAnimBase()->GetModel(ANIMBASE_MODEL_HEAD);

    float fBaseSpeed = 1.0f;
    if (pBody)
    {
        fBaseSpeed = pBody->GetBaseAnimationSpeed();
    }
    else if (pHead)
    {
        fBaseSpeed = pHead->GetBaseAnimationSpeed();
    }

    if (fBaseSpeed > 0.0f)
    {
        fTimeFactor = fTimeFactor / fBaseSpeed;
    }

    if (pBody)
    {
        pBody->SetAnimationSpeed(fTimeFactor);
    }
    if (pHead)
    {
        pHead->SetAnimationSpeed(fTimeFactor);
    }
}

// PC 0x004B7650
void CCreature::SetTimeFactorProjectiles(float fFactor)
{
    CCampaign* pCampaign = g_pAppBase->m_pCampaign;
    int nProjectiles = pCampaign->m_aLists[OBJECTSTORAGE_LIST_PROJECTILE].m_nNumPersistent;

    for (int i = 0; i < nProjectiles; i++)
    {
        CGameObject* pObject = pCampaign->m_aLists[OBJECTSTORAGE_LIST_PROJECTILE].GetElementAt(i);
        if (pObject && pObject->AsCProjectile())
        {
            CProjectile* pProjectile = pObject->AsCProjectile();
            if (pProjectile->m_oidCreator == GetId())
            {
                float fTimeFactor = fFactor * pProjectile->m_fTimeFactor;
                pProjectile->m_fTimeFactor = fTimeFactor;

                if (pProjectile->m_pAnimBase)
                {
                    Gob* pModel = pProjectile->m_pAnimBase->GetModel(ANIMBASE_MODEL_BODY);
                    if (pModel)
                    {
                        pModel->SetAnimationSpeed(fTimeFactor);
                    }
                }
            }
        }
    }
}

// PC 0x004B7700
BOOL CCreature::IsTargetInYawRange(CGameObject* pTarget, int bHalfRange)
{
    const Vector& vTarget = pTarget->GetCGameObject_Positional()->GetPosition();

    Vector vToTarget(vTarget.m_fX - m_cPositional.m_vPosition.m_fX, vTarget.m_fY - m_cPositional.m_vPosition.m_fY, 0.0f);
    Vector vFacing(m_cPositional.m_vOrientation.m_fX, m_cPositional.m_vOrientation.m_fY, 0.0f);
    vToTarget.FastNormalize();
    vFacing.FastNormalize();

    float fRange = m_fLookAtYawRange + 5.0f;
    if (bHalfRange)
    {
        fRange = fRange * 0.5f;
    }

    return vFacing * vToTarget >= cos(fRange * DEG_TO_RAD);
}

// PC 0x004B77C0
void CCreature::EndLookAt()
{
    Gob* pHead = GetAnimBase()->GetModel(ANIMBASE_MODEL_HEAD);
    Gob* pBody = GetAnimBase()->GetModel(ANIMBASE_MODEL_BODY);

    if (pHead)
    {
        pHead->EndLookAtAnimate();
    }
    if (pBody)
    {
        pBody->EndLookAtAnimate();
    }
}

// PC 0x004B7C50
int CCreature::ModifyDamageChiGiven(int nDamage)
{
    int nModified = (int)(nDamage * GetCurrentStyleDescriptor()->m_fChiDamageModifier);

    if (AsCPlayerCreature() && nModified > 0)
    {
        CGameOptions* pOptions = g_pAppBase->m_pGameOptions;
        nModified = (int)(nModified * pOptions->m_afDamageGivenModifier[pOptions->m_nCombatDifficulty]);
        if (nModified <= 1)
        {
            nModified = 1;
        }
    }

    return nModified;
}

// PC 0x004B7CE0
int CCreature::ModifyDamageFocusGiven(int nDamage)
{
    int nModified = (int)(nDamage * GetCurrentStyleDescriptor()->m_fFocusDamageModifier);

    if (AsCPlayerCreature() && nModified > 0)
    {
        CGameOptions* pOptions = g_pAppBase->m_pGameOptions;
        nModified = (int)(nModified * pOptions->m_afDamageGivenModifier[pOptions->m_nCombatDifficulty]);
        if (nModified <= 1)
        {
            nModified = 1;
        }
    }

    return nModified;
}

// PC 0x004B7D70
int CCreature::ModifyDamageDrunkGiven(int nDamage)
{
    int nModified = (int)(nDamage * GetCurrentStyleDescriptor()->m_fDrunkDamageModifier);

    if (AsCPlayerCreature() && nModified > 0)
    {
        CGameOptions* pOptions = g_pAppBase->m_pGameOptions;
        nModified = (int)(nModified * pOptions->m_afDamageGivenModifier[pOptions->m_nCombatDifficulty]);
        if (nModified <= 1)
        {
            nModified = 1;
        }
    }

    return nModified;
}

// PC 0x004B7E00
int CCreature::ModifyDamageEffectGiven(int nDamage)
{
    int nModified = (int)(nDamage * GetCurrentStyleDescriptor()->m_fEffectDamageModifier);

    if (AsCPlayerCreature() && nModified > 0)
    {
        CGameOptions* pOptions = g_pAppBase->m_pGameOptions;
        nModified = (int)(nModified * pOptions->m_afDamageGivenModifier[pOptions->m_nCombatDifficulty]);
        if (nModified <= 1)
        {
            nModified = 1;
        }
    }

    return nModified;
}

// PC 0x004B7E90
int CCreature::GetCurrentAnimation()
{
    return m_pCombatAnimation->GetCurrentAnimationIndex();
}

// PC 0x004B8030
void CCreature::DisableCreatureCombatAI(int bDisable)
{
    m_bDisableCombatAI = bDisable;

    if (m_nCombatState && bDisable)
    {
        m_pCombatAI->StopBlocking();
        m_pCombatAI->Reset();
        m_pCombatAnimation->PlayReadyAnimation(-1.0f);
    }
    else if (m_nCombatState && !bDisable)
    {
        m_pCombatAI->Initialize(GetId());
    }
}

// PC 0x004B80A0
void CCreature::DisableCreatureCombatAIFromScripting(int bDisable)
{
    m_bDisableCombatAIFromScripting = bDisable;

    if (m_nCombatState && bDisable)
    {
        m_pCombatAI->StopBlocking();
        m_pCombatAI->Reset();
        m_pCombatAnimation->PlayReadyAnimation(-1.0f);
    }
    else if (m_nCombatState && !bDisable)
    {
        m_pCombatAI->Initialize(GetId());
    }
}

// PC 0x004B8130
void CCreature::SetCombatProbabilities(float* pProbabilities)
{
    m_fProbabilityAttack = pProbabilities[0];
    m_fProbabilityBlock = pProbabilities[1];
    m_fProbabilityHeal = pProbabilities[2];
    m_fProbabilityMove = pProbabilities[3];
    m_fProbabilitySwitchStyle = pProbabilities[4];
    m_fProbabilityIdle = pProbabilities[5];
}

// PC 0x004B8170
int CCreature::CompAurPart(const void* pFirst, const void* pSecond)
{
    CAurPart* pPart1 = *(CAurPart**)pFirst;
    CAurPart* pPart2 = *(CAurPart**)pSecond;

    char* szName1 = pPart1->Name();
    char* szName2 = pPart2->Name();

    int nIndex1 = atol(szName1 + 8);
    int nIndex2 = atol(szName2 + 8);

    return nIndex1 - nIndex2;
}

// PC 0x004B81B0
int CCreature::StopLipSync()
{
    if (GetAnimBase())
    {
        return GetAnimBase()->SetAnimationVisemes(NULL, NULL, NULL, 0, 0.0f, FALSE);
    }

    return FALSE;
}

// PC 0x004B81F0
BOOL CCreature::GetStatus(unsigned short nStatus)
{
    return m_cStatusList.HasStatus(nStatus);
}

// PC 0x004B8200
BOOL CCreature::GetStatus(unsigned short nStatus, unsigned long nReason)
{
    return m_cStatusList.HasStatus(nStatus, nReason);
}

// PC 0x004B8210
int CCreature::GetStatusFlag(unsigned short nStatus)
{
    int nFlag = -1;

    CStatus* pStatus = m_cStatusList.GetStatus(nStatus);
    if (pStatus)
    {
        nFlag = pStatus->m_nFlag;
    }

    return nFlag;
}

// PC 0x004B8240
void CCreature::SetAggressivenessValue(unsigned short nAggressiveness)
{
    if (nAggressiveness > 9)
    {
        m_nAggressiveness = 9;
    }
    else
    {
        m_nAggressiveness = nAggressiveness;
    }

    m_pCombatAI->m_nAggressiveness = m_nAggressiveness;
}

// PC 0x004B8280
void CCreature::SetWalkAnimation()
{
    if (m_bEnableOrientationChange)
    {
        ClearBit(GAMEOBJECT_BIT_SCRIPTED_ANIMATION);
        m_cAnimationController.SetAnimation(0, 1.0f, FALSE, 0.0f, NULL);
    }
}

// PC 0x004B82B0
void CCreature::AcquireWeapon(int nWeapon, int nCount, int bSilent)
{
    if (AsCPlayerCreature() && !bSilent)
    {
        CFloatyManager().CreateFloatyTextFireAndForget(this, FLOATY_TYPE_ACQUIRE, 41777);
    }

    GetCGameObject_Inventory()->AddItem(nWeapon, nCount, FALSE);
}

// PC 0x004B8340
int CCreature::GetFocusTimeMax()
{
    return (int)(m_cFocus.GetPacketsMax() * 5.0f);
}

// PC 0x004B83A0
float CCreature::GetFocusPacketsRemaining()
{
    return m_cFocus.GetPacketsMax() * (m_cFocus.m_fStatCur / m_cFocus.m_fStatMax);
}

// PC 0x004B83F0
void CCreature::HealFocusToFull()
{
    m_cFocus.SetStatCur(m_cFocus.m_fStatMax);
}

// PC 0x004B8410
void CCreature::PlayHealSound()
{
    unsigned long nTime = (unsigned long)(g_pAppBase->m_pWorldTimer->GetSnapshotTime() / 1000000);

    if (nTime - m_nLastHealSoundTime >= 5)
    {
        SoundSource_PlaySoundSet(SOUNDSET_ENTRY_HEAL);
        m_nLastHealSoundTime = nTime;
    }
    else
    {
        g_pAppBase->m_pGuiManager->PlayGuiSound(GUI_SOUND_HEAL_DENIED);
    }
}

// PC 0x004B84A0
void CCreature::PlayAttackSound()
{
    if (m_nAttackSoundDelay > 0)
    {
        m_nAttackSoundDelay--;
        SoundSource_PlaySoundSet(SOUNDSET_ENTRY_ATTACK);
    }
    else
    {
        m_nAttackSoundDelay = (rand() % 5) * 2 + 15;
        SoundSource_PlaySoundSet(SOUNDSET_ENTRY_BATTLECRY);
    }
}

// PC 0x004B87E0
void CCreature::ResetAppearanceType()
{
    m_nAppearance = ((CResCreature*)m_pStaticCResObject)->m_nAppearance;
}

// PC 0x004B87F0
void CCreature::SetCombatTemplate(unsigned short nTemplate)
{
    if (m_nCombatTemplate != nTemplate)
    {
        m_nCombatTemplate = nTemplate;
        m_pCombatAI->SetCreatureVariables(GetId(), 0, FALSE);
        m_pCombatAI->SetInitialProbabilities();
    }
}

// PC 0x004B8840
BOOL CCreature::GetIsNeutral()
{
    BOOL bNeutral = FALSE;
    int nFaction = GetCGameObject_AI()->m_nFaction;
    if (nFaction == STANDARD_FACTION_NEUTRAL || nFaction < 0 || nFaction > STANDARD_FACTION_LAST)
    {
        bNeutral = TRUE;
    }
    return bNeutral;
}

// PC 0x004B8870
void CCreature::DeactivateNeutralBehavior()
{
    int nFaction = GetCGameObject_AI()->m_nFaction;
    if (nFaction == STANDARD_FACTION_NEUTRAL || nFaction < 0 || nFaction > STANDARD_FACTION_LAST)
    {
        if (m_pCombatAI->GetNeutralStatus(NEUTRAL_STATUS_BEHAVIOR))
        {
            unsigned long nEffectId = m_pCombatAI->GetNeutralStatusFlag(NEUTRAL_STATUS_BEHAVIOR);
            m_cEffects.RemoveEffectById(nEffectId, FALSE);
        }
        m_pCombatAI->ClearNeutralStatus();
        m_pCombatAnimation->m_nNeutralAnimation = -1;
    }
}

// PC 0x004B88E0
BOOL CCreature::GetNeutralCombatWalk()
{
    int nFaction = GetCGameObject_AI()->m_nFaction;
    return (nFaction != STANDARD_FACTION_NEUTRAL && nFaction >= 0 && nFaction <= STANDARD_FACTION_LAST) ||
           !m_pCombatAI->GetNeutralStatus(NEUTRAL_STATUS_COMBAT_WALK);
}

// PC 0x004B8920
BOOL CCreature::GetIsSelectedHenchman()
{
    BOOL bSelected = FALSE;

    CPlayerCreature* pPlayer = g_pAppBase->m_pCampaign->GetPlayerCreature();
    if (pPlayer && pPlayer->GetCurrentHenchmenObjectId() == GetId())
    {
        bSelected = TRUE;
    }

    return bSelected;
}

// PC 0x004B8960
BOOL CCreature::GetIsHenchman()
{
    return m_bIsHenchman;
}

// PC 0x004B8970
BOOL CCreature::CheckHexGrid()
{
    BOOL bValid = TRUE;

    if (g_pAppBase->m_pCampaign->m_nHexGridSize > 0)
    {
        bValid = m_bHexGridValid;
    }

    return bValid;
}

// PC 0x004B8DF0
void CCreature::UpdateIsAllowedToFade(bool bAllowed)
{
    if (m_pAnimBase)
    {
        if (m_pAnimBase->GetModel(ANIMBASE_MODEL_BODY))
        {
            m_pAnimBase->GetModel(ANIMBASE_MODEL_BODY)->SetLODFadingEnabled(bAllowed);
        }
        if (m_pAnimBase->GetModel(ANIMBASE_MODEL_HEAD))
        {
            m_pAnimBase->GetModel(ANIMBASE_MODEL_HEAD)->SetLODFadingEnabled(bAllowed);
        }
    }
}

// PC 0x004B8E70
void CCreature::SetTravelGiver(int bTravelGiver)
{
    m_bTravelGiver = bTravelGiver;
}

// PC 0x004B8E80
BOOL CCreature::IsBossCreature()
{
    return m_pCombatAI->m_bBoss;
}

// PC 0x004B8E90
void CCreature::ApplyPauseType()
{
    C2DA* pPauseTypes = g_pRules->m_p2DArrays->Get2DA(TWODA_PAUSETYPES);
    if (pPauseTypes)
    {
        int nValue = 0;

        pPauseTypes->GetINTEntry(m_nPauseType, CExoString("MoreModFlags"), &nValue);
        m_nAnimModFlags |= nValue;

        m_nAnimGroupsToggled = 0;
        unsigned long nBlocked = m_pAppearance->m_nAnimGroupsBlocked;

        pPauseTypes->GetINTEntry(m_nPauseType, CExoString("MoreGroupsBlocked"), &nValue);
        m_nAnimGroupsToggled ^= nValue & ~nBlocked;

        pPauseTypes->GetINTEntry(m_nPauseType, CExoString("LessGroupsBlocked"), &nValue);
        m_nAnimGroupsToggled ^= nValue & nBlocked;
    }
}

// PC 0x004B8FD0
BOOL CCreature::IsMoving()
{
    return !equal(m_cPositional.m_vPosition - m_vFarPosition, Vector(0.0f, 0.0f, 0.0f));
}

// PC 0x004B9460
void CCreature::ResetHeight()
{
    if (GetAnimBase() && GetAnimBase()->GetModel(ANIMBASE_MODEL_BODY))
    {
        GetAnimBase()->GetModel(ANIMBASE_MODEL_BODY)->SetObjectScale(1.0f, true);

        if (GetAnimBase() && GetAnimBase()->GetModel(ANIMBASE_MODEL_HEAD))
        {
            GetAnimBase()->GetModel(ANIMBASE_MODEL_HEAD)->SetObjectScale(1.0f, true);
        }
    }
}

// PC 0x004BA1D0
void AttackSoundEvent(CAurObject* pObject, char* szEvent, void* pUserData, void* pEventData)
{
    if (g_pExoSound->m_cSoundLimiter.UnderLimit_WithCreatureCheck(SOUND_LIMITER_ATTACK, (CCreature*)pUserData))
    {
        ((CCreature*)pUserData)->PlayAttackSound();
        g_pExoSound->m_cSoundLimiter.Increment(SOUND_LIMITER_ATTACK);
    }
}

// PC 0x004BA210
int CCreature::PlayAnimationBySpeed(int nAnimation, int bLoop)
{
    if (m_cStatusList.HasStatus(STATUS_STUNNED) || m_cStatusList.HasStatus(STATUS_KNOCKED_DOWN) ||
        GetBit(GAMEOBJECT_BIT_ANIMATION_LOCKED) ||
        (m_nCombatState && !m_pCombatAnimation->IsMovementAllowed()))
    {
        return FALSE;
    }

    if (GetCGameObject_AI()->GetCurrentActionId() == ACTION_PLAYANIMATION)
    {
        return FALSE;
    }
    if (m_nTurnAnimation != 0xFFFF)
    {
        return FALSE;
    }
    if (GetCGameObject_AI()->GetCurrentActionId() == ACTION_MOVETOPOINT)
    {
        return FALSE;
    }

    if (GetCGameObject_AI()->m_oidConversationOwner != CObjectId::INVALID_OID)
    {
        CObjectId oidOwner = GetCGameObject_AI()->m_oidConversationOwner;
        CGameObject* pOwner = g_pAppBase->m_pCampaign->GetGameObject(oidOwner);
        if (pOwner && pOwner->GetCGameObject_AI() && pOwner->GetCGameObject_AI()->m_pConversation)
        {
            if (!pOwner->GetCGameObject_AI()->m_bInConversation)
            {
                return FALSE;
            }
        }
        else
        {
            GetCGameObject_AI()->SetConversationOwner(CObjectId::INVALID_ID);
        }
    }

    if (GetBit(GAMEOBJECT_BIT_SCRIPTED_ANIMATION))
    {
        return FALSE;
    }

    return m_cAnimationController.PlayAnimationBySpeed(nAnimation, bLoop);
}

// PC 0x004BA340
unsigned long CCreature::GetAnimModFlags()
{
    unsigned long nFlags = m_pAppearance->m_nAnimModFlags | m_nAnimModFlags;

    if (GetIsHealthLow())
    {
        nFlags |= ANIMMOD_FLAG_INJURED;
    }
    if (m_cStatusList.HasStatus(STATUS_DRUNK))
    {
        nFlags |= ANIMMOD_FLAG_DRUNK;
    }
    if (m_fAnimModTimer < 0.2f && (m_fAnimModTime > 2.0f || (m_fAnimModTime > 0.4f && AsCPlayerCreature())))
    {
        return nFlags | ANIMMOD_FLAG_IDLE;
    }

    return nFlags;
}

// PC 0x004BB8D0
BOOL CCreature::IsInvulnerable(int bCheckMinimumHealth)
{
    BOOL bInvulnerable = FALSE;

    if (m_pTriggerList->IsInCombatAreaCutsceneMode(TRUE) ||
        m_pCombatAI->GetNeutralStatus(NEUTRAL_STATUS_INVULNERABLE) ||
        GetBit(GAMEOBJECT_BIT_PLOT) ||
        (bCheckMinimumHealth && m_nMinimumHealth >= GetHealth()) ||
        ((AsCPlayerCreature() || (GetIsSelectedHenchman() && GetHealth() > 0)) &&
         g_pAppBase->m_pCampaign->GetPlayerCreature()->m_pCheats &&
         g_pAppBase->m_pCampaign->GetPlayerCreature()->m_pCheats->m_bInvulnerable))
    {
        return TRUE;
    }

    return bInvulnerable;
}

// PC 0x004BBB00
void CCreature::SetFocus(float fFocus)
{
    if (!m_pTriggerList->IsInCombatAreaCutsceneMode(TRUE))
    {
        m_cFocus.SetStat(fFocus, TRUE);
    }
}

// PC 0x004BBB30
void CCreature::SetDrunk(float fDrunk)
{
    if (!m_pTriggerList->IsInCombatAreaCutsceneMode(TRUE))
    {
        m_fDrunk = fDrunk;
        if (m_pStaticCResObject && m_fDrunk > GetDrunkBase())
        {
            m_fDrunk = (float)GetDrunkBase();
        }
    }
}

// PC 0x004BBF20
void CCreature::RemoveSlamVisualEffect()
{
    int nEffect = CRUST_EFFECT_SLAM;
    if (IsLarge())
    {
        nEffect = CRUST_EFFECT_SLAM_LARGE;
    }

    if (CCrustEffect::IsEffectActive(GetId(), nEffect, TRUE))
    {
        CCrustEffect::Finish(GetId(), nEffect, FALSE);
    }
}

// PC 0x004BBF70
void CCreature::SlamVFXCallBack(CAurObject* pObject, char* szEvent, void* pUserData, void* pEventData)
{
    CCreature* pCreature = (CCreature*)pUserData;

    if (!pCreature->m_cStatusList.HasStatus(STATUS_NO_SLAM_EFFECT))
    {
        int nEffect = CRUST_EFFECT_SLAM;
        if (pCreature->IsLarge())
        {
            nEffect = CRUST_EFFECT_SLAM_LARGE;
        }

        CCrustEffect::Create(nEffect, pCreature->GetId(), EFFECT_LOD_ALWAYS, -2, TRUE, FALSE, TRUE);
    }
}

// PC 0x004CF410
void CCreature::RegisterCombatCallbacks()
{
    DeregisterCombatCallbacks();

    Gob* pModel = GetAnimBase()->GetModel(ANIMBASE_MODEL_BODY);

    m_pCombatAnimationCallBack = pModel->RegisterStringCallBack(CCreature::CombatAnimationCallBack, "*", this, 10.0f, true);
    m_bCombatCallbacks = TRUE;
    m_pCombatSpellAnimationCallBack = pModel->RegisterStringCallBack(CCreature::CombatSpellAnimationCallBack, "Cast", this, 10.0f, true);
    m_pCombatCollisionActivationCallBack = pModel->RegisterStringCallBack(CCreature::CombatCollisionActivationCallBack, "HitOn", this, 10.0f, true);
    m_pCombatCollisionDeactivationCallBack = pModel->RegisterStringCallBack(CCreature::CombatCollisionDeactivationCallBack, "HitOff", this, 10.0f, true);
    m_pSlamCallBack = pModel->RegisterStringCallBack(CCreature::SlamCallBack, "slam", this, 10.0f, true);
    m_pSlamVFXCallBack = pModel->RegisterStringCallBack(CCreature::SlamVFXCallBack, "slamfx", this, 10.0f, true);
}

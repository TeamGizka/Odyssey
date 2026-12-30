#include <float.h>
#include <math.h>

#include "cobject.h"
#include "MutableGFF.h"
#include "carea.h"
#include "cclientexoapp.h"
#include "cparty.h"
#include "ccreature.h"
#include "cvisualeffectsmanager.h"
#include "ceffect.h"
#include "AnimationEvent.h"
#include "cgametimer.h"
#include "gameobjectarray.h"
#include "IGraphicsInterface.h"
#include "FloatyManager.h"
#include "splotmanager.h"
#include "GameModeController.h"
#include "m2da.h"
#include "rules.h"

// PC 0x00694CD0
void CCObject::SetId(unsigned int nId)
{
    m_idSelf.Set(nId);
}

// PC 0x00694CE0
void CCObject::SetOrientation(const Math::Vector3f& vOrientation)
{
    m_vOrientation = vOrientation;
    OnOrientationChanged();
}

// PC 0x00694D10
void CCObject::GetDebugString(ECBase::ECString& sDebug)
{
    CGameObject::GetDebugString(sDebug);
    sDebug = sDebug + L" Tag:" + m_sTag;
}

// PC 0x00694DB0
bool CCObject::CreateAnimBase(int nAnimBaseType)
{
    bool bFirst = !m_bAnimBaseCreated;
    m_bAnimBaseCreated = true;
    if (m_pAnimBase == 0)
    {
        m_pAnimBase = AnimBase::Create(nAnimBaseType);
    }
    return bFirst;
}

// PC 0x00694DF0
bool CCObject::IsCloseToCamera() const
{
    if (GetDistanceToCamera(this) > 60.0)
    {
        return false;
    }
    return true;
}

// PC 0x00694E10
void CCObject::SetHighlightable(bool bHighlightable)
{
    m_bHighlightable = bHighlightable;
}

// PC 0x00694E20
bool CCObject::HasAnimation(int nAnimation) const
{
    return m_pAnimBase->GetAnimationTime(nAnimation, 0) > 0.0f;
}

// PC 0x00694E50
int CCObject::GetAnimationLength(int nAnimation) const
{
    if (m_pAnimBase)
    {
        return m_pAnimBase->GetAnimationLength(nAnimation);
    }
    return 0;
}

// PC 0x00694E70
bool CCObject::IsAnimationLooping(int nAnimation) const
{
    bool bLooping = false;
    if (m_pAnimBase)
    {
        bLooping = m_pAnimBase->IsAnimationLooping(nAnimation) != 0;
    }
    return bLooping;
}

// PC 0x00694E90
bool CCObject::HandleAnimStartEvent(AnimationEvent* pEvent)
{
    int nAnimation = pEvent->GetAnimationId();
    m_pAnimBase->SetAnimationBlend(nAnimation, 0.0f, -1.0f, 0);
    m_pAnimBase->StopAnimation(nAnimation);
    return true;
}

// PC 0x00694EE0
bool CCObject::HandleAnimationEvent(AnimationEvent* pEvent, bool bSkip)
{
    bool bHandled = false;
    if (!bSkip)
    {
        switch (pEvent->m_nType)
        {
        case ANIMATION_EVENT_IMPACT:
            HandleImpactEvent();
            bHandled = true;
            break;
        case ANIMATION_EVENT_PROJECTILE_FIRE:
            bHandled = HandleProjectileFireEvent(pEvent);
            break;
        case ANIMATION_EVENT_BLEND_START:
            bHandled = HandleBlendStartEvent(pEvent);
            break;
        case ANIMATION_EVENT_ANIM_DONE:
            bHandled = HandleAnimDoneEvent(pEvent);
            break;
        case ANIMATION_EVENT_EMITTER_DETONATE:
            bHandled = HandleEmitterDetonateEvent(pEvent);
            break;
        case ANIMATION_EVENT_GAME_SPEED:
            bHandled = HandleGameSpeedEvent(pEvent);
            break;
        case ANIMATION_EVENT_VFX_INSTANT:
            bHandled = HandleVFXInstantEvent(pEvent);
            break;
        }
    }
    return bHandled;
}

// PC 0x00694FC0
bool CCObject::HasSkeleton() const
{
    AnimBase* pAnimBase = m_pAnimBase;
    if (pAnimBase != NULL)
    {
        return pAnimBase->HasSkeleton();
    }
    return false;
}

// PC 0x00694FE0
int CCObject::GetBlendTime(int nDuration, float fBlendFlag)
{
    int nPercent = 20;
    double dEpsilon = 0.000001f;
    if ((fBlendFlag + dEpsilon < -2.0 || !(fBlendFlag - dEpsilon <= -2.0)) &&
        !(fBlendFlag + dEpsilon < -3.0) && fBlendFlag - dEpsilon <= -3.0)
    {
        nPercent = 5;
    }
    return nDuration * nPercent / 100;
}

// PC 0x00695060
void CCObject::SetFade(float fAlpha, bool bPaused)
{
    m_fFadeAlpha = fAlpha;
    m_bAnimationsPaused = bPaused;
}

// PC 0x00695080
bool CCObject::ApplyFade(bool bForce)
{
    AnimBase* pAnimBase = m_pAnimBase;
    if (pAnimBase == 0)
    {
        return false;
    }
    float fSpeed = m_fAnimationSpeedScale * m_fFadeAlpha;
    if (!bForce &&
        fSpeed == 1.0f &&
        m_fAppliedAnimationSpeedScale == m_fAnimationSpeedScale &&
        (fSpeed != 1.0f || m_fAppliedFadeAlpha == 1.0f) &&
        m_bAnimationsPaused == m_bAppliedAnimationsPaused)
    {
        return false;
    }
    bool bResult = pAnimBase->SetAnimationSpeed(fSpeed, m_bAnimationsPaused);
    m_fAppliedFadeAlpha = m_fFadeAlpha;
    m_bAppliedAnimationsPaused = m_bAnimationsPaused;
    m_fAppliedAnimationSpeedScale = m_fAnimationSpeedScale;
    return bResult;
}

// PC 0x00695140
float CCObject::GetFadeAlpha() const
{
    return m_fAppliedFadeAlpha;
}

// PC 0x00695150
bool CCObject::IsAreaLoaded() const
{
    CCArea* pArea = GetArea();
    if (pArea)
    {
        return pArea->IsLoaded();
    }
    return false;
}

// PC 0x00695170
void CCObject::UpdateAreaPosition(int nReason)
{
    UpdateVisibility();
}

// PC 0x00695180
CCArea* CCObject::GetCurrentArea() const
{
    CCArea* pArea = GetArea();
    if (pArea)
    {
        return pArea->AsArea();
    }
    return 0;
}

// PC 0x006951A0
void CCObject::SetAnimationRoom()
{
    if (m_pAnimBase)
    {
        m_pAnimBase->SetRoom(m_pCurrentRoom);
    }
}

// PC 0x006951C0
bool CCObject::IsSelectable() const
{
    return m_bSelectable;
}

// PC 0x006951D0
void CCObject::ResetFade()
{
    m_nFadeState = FADE_STATE_VISIBLE;
    m_nTargetFadeState = FADE_STATE_VISIBLE;
    SetFade(1.0f, false);
    ApplyFade(false);
}

// PC 0x00695200
void CCObject::SetWeaponState(int nWeaponState)
{
    AnimBase* pAnimBase = GetAnimBase();
    if (pAnimBase)
    {
        pAnimBase->SetWeaponState(nWeaponState, true);
    }
}

// PC 0x00695220
void CCObject::QueueWeaponState(int nWeaponState)
{
    AnimBase* pAnimBase = GetAnimBase();
    if (pAnimBase)
    {
        pAnimBase->SetWeaponSet(nWeaponState);
    }
}

// PC 0x00695240
int CCObject::GetWeaponState() const
{
    int nWeaponState = 0;
    AnimBase* pAnimBase = GetAnimBase();
    if (pAnimBase)
    {
        nWeaponState = pAnimBase->GetWeaponState();
    }
    return nWeaponState;
}

// PC 0x00695260
int CCObject::GetLevelOfDetail() const
{
    AnimBase* pAnimBase = GetAnimBase();
    if (pAnimBase)
    {
        return pAnimBase->GetLevelOfDetail();
    }
    return 0;
}

// PC 0x006952A0
void CCObject::PushPreConversationLevelOfDetail()
{
    m_nPreConversationWeaponState = GetWeaponState();
    m_nPreConversationLevelOfDetail = GetAnimationLevelOfDetail();
}

// PC 0x006952C0
void CCObject::PopPreConversationLevelOfDetail()
{
    QueueWeaponState(m_nPreConversationWeaponState);
    SetLevelOfDetail(m_nPreConversationLevelOfDetail);
    m_nPreConversationWeaponState = 0;
    m_nPreConversationLevelOfDetail = -1;
}

// PC 0x00695300
BOOL CCObject::IsDead() const
{
    return GetCurrentHealth() <= 0;
}

// PC 0x00695320
float CCObject::GetCombinedPersonalSpace(CCObject* pFirst, CCObject* pSecond)
{
    float fSpace = 0.0f;
    if (pFirst)
    {
        fSpace += pFirst->GetPersonalSpace();
    }
    if (pSecond)
    {
        fSpace += pSecond->GetPersonalSpace();
    }
    return fSpace;
}

// PC 0x00695360
void CCObject::RemoveVisualEffect(int nEffectId, int nTarget)
{
    CCVisualEffectsManager::GetInstance()->RemoveEffect(nEffectId, nTarget);
}

// PC 0x00695380
void CCObject::SetEffectsVisible(bool bVisible)
{
    AnimBase* pAnimBase = GetAnimBase();
    pAnimBase->SetEffectsVisible(bVisible);
}

// PC 0x00695390
bool CCObject::IsLoopingAnimation(int nAnimation) const
{
    if (GetAnimBase())
    {
        return GetAnimBase()->IsLooping(nAnimation);
    }
    return AnimationTable::GetLooping(nAnimation, true) == 1;
}

// PC 0x006953C0
bool CCObject::CanReceiveEffects() const
{
    if (GetAppearanceClass() != APPEARANCE_CLASS_NO_EFFECTS)
    {
        return true;
    }
    return false;
}

// PC 0x006953E0
bool CCObject::IsEventOfType(ScriptEventData* pData, int nType)
{
    return pData->m_nEventType == nType;
}

// PC 0x006954C0
void CCObject::UpdateGroundData()
{
    if (!m_bGroundDataValid)
    {
        m_vGroundNormal = Math::Vector3f(0.0f, 0.0f, 1.0f);
        m_fGroundZ = m_vPosition.z;
        CCArea* pArea = GetArea();
        if (pArea)
        {
            m_fGroundZ = pArea->ComputeZValue(m_vPosition, 0, m_vGroundNormal);
            m_bGroundDataValid = true;
        }
    }
}

// PC 0x00695540
void CCObject::SetPos(const Math::Vector3f& vPosition, bool bForce)
{
    if (bForce || !vPosition.IsEqual(m_vPosition))
    {
        Math::Vector3f vOldPosition;
        vOldPosition.x = m_vPosition.x;
        vOldPosition.y = m_vPosition.y;
        vOldPosition.z = m_vPosition.z;
        m_vPosition = vPosition;
        m_bGroundDataValid = false;
        OnPositionChanged(vOldPosition, false);
    }
}

// PC 0x006955C0
void CCObject::OnOrientationChanged()
{
    AnimBase* pAnimBase = GetAnimBase();
    if (pAnimBase)
    {
        pAnimBase->SetFacingSmooth(m_vOrientation, m_nObjectType == CGameObject::OBJECT_TYPE_VFX);
    }
    m_attrFacing.Set(Math::Vector3f::GetFacing(m_vOrientation));
}

// PC 0x00695640
bool CCObject::IsTargetable() const
{
    if (m_bSelectable && IsActive() && m_bTargetable)
    {
        return true;
    }
    return false;
}

// PC 0x00695670
bool CCObject::HasAnimationTree() const
{
    AnimBase* pAnimBase = GetAnimBase();
    if (pAnimBase != NULL)
    {
        return pAnimBase->m_pAnimationTree != NULL;
    }
    return false;
}

// PC 0x00695690
int CCObject::GetCurrentAnimation() const
{
    AnimBase* pAnimBase = m_pAnimBase;
    if (pAnimBase)
    {
        return pAnimBase->m_nCurrentAnimation;
    }
    return 0;
}

// PC 0x006956B0
int CCObject::GetIdleAnimation() const
{
    AnimBase* pAnimBase = m_pAnimBase;
    if (pAnimBase)
    {
        return pAnimBase->m_nIdleAnimation;
    }
    return 0;
}

// PC 0x006956D0
void CCObject::SetLoopingAnimation(int nAnimation)
{
    if (IsLoopingAnimation(nAnimation))
    {
        AnimBase* pAnimBase = GetAnimBase();
        if (pAnimBase)
        {
            pAnimBase->m_nLoopingAnimation = nAnimation;
        }
    }
}

// PC 0x00695700
int CCObject::GetLoopingAnimation() const
{
    AnimBase* pAnimBase = m_pAnimBase;
    if (pAnimBase)
    {
        return pAnimBase->m_nLoopingAnimation;
    }
    return 0;
}

// PC 0x00695720
void CCObject::SetTargetPosition(const Math::Vector3f& vPosition)
{
    AnimBase* pAnimBase = GetAnimBase();
    if (pAnimBase)
    {
        pAnimBase->m_vTargetPosition = vPosition;
        pAnimBase->m_bHasTargetPosition = true;
    }
}

// PC 0x00695750
void CCObject::SetTargetFacing(float fFacing)
{
    AnimBase* pAnimBase = GetAnimBase();
    if (pAnimBase)
    {
        pAnimBase->m_bHasTargetFacing = true;
        pAnimBase->m_fTargetFacing = fFacing;
    }
}

// PC 0x00695780
void CCObject::SetMotionType(int nMotionType)
{
    AnimBase* pAnimBase = GetAnimBase();
    if (pAnimBase)
    {
        pAnimBase->m_nMotionType = nMotionType;
    }
}

// PC 0x006957A0
int CCObject::GetAnimationSequenceLength(int nAnimation)
{
    int nLength = 0;
    if (m_pAnimBase == 0)
    {
        return 0;
    }
    if (IsLoopingAnimation(nAnimation))
    {
        return m_pAnimBase->GetAnimationLength(nAnimation);
    }
    if (AnimationTable::IsCombatAnimation(nAnimation))
    {
        if (AnimationTable::GetAnimationOfType(ANIMATION_TYPE_ATTACK) != -1)
        {
            int nTotal = m_pAnimBase->GetAnimationLength(nAnimation);
            CCCreature* pCreature = AsCreature();
            if (pCreature)
            {
                nTotal += m_pAnimBase->GetAnimationLength(pCreature->GetAttackRecoveryAnimation());
            }
            return nTotal;
        }
        if (AnimationTable::GetAnimationOfType(ANIMATION_TYPE_RECOVERY) != -1)
        {
            int nTotal = m_pAnimBase->GetAnimationLength(nAnimation);
            CCCreature* pCreature = AsCreature();
            if (pCreature)
            {
                nTotal += m_pAnimBase->GetAnimationLength(pCreature->GetRecoveryAnimation());
            }
            return nTotal;
        }
    }
    int nCount = 0;
    do
    {
        nLength += m_pAnimBase->GetAnimationLength(nAnimation);
        nAnimation = AnimBase::GetNextAnimation(nAnimation);
        ++nCount;
    }
    while (!IsLoopingAnimation(nAnimation) && nCount < 5);
    return nLength;
}

// PC 0x006958A0
bool CCObject::HandleEmitterDetonateEvent(AnimationEvent* pEvent)
{
    AnimBase* pAnimBase = GetAnimBase();
    pAnimBase->m_pModelHolder->m_pModel->DetonateEmitter(pEvent->m_nParameter);
    return true;
}

// PC 0x006958D0
Graphics::IModel* CCObject::GetModel() const
{
    AnimBase* pAnimBase = GetAnimBase();
    if (pAnimBase)
    {
        return pAnimBase->m_pModelHolder->m_pModel;
    }
    return 0;
}

// PC 0x006958F0
void CCObject::StartAnimation(int nAnimation, float fSpeed, float fBlendIn, float fWeight, ECBase::ECString sBlendTree, ECBase::ECString sOverlay, bool bAttach)
{
    GetAnimBase()->StartAnimation(nAnimation, fSpeed, fBlendIn, fWeight, sBlendTree, sOverlay, bAttach);
    if (bAttach)
    {
        GetAnimBase()->SetPosition(m_vPosition, m_vOrientation);
    }
}

// PC 0x00695970
void CCObject::ClearPositionUpdate()
{
    m_bPositionUpdatePending = false;
}

// PC 0x00695980
void CCObject::AnimatePositionAndOrientation(float fDeltaTime)
{
    AnimBase* pAnimBase = GetAnimBase();
    if (pAnimBase)
    {
        Math::Vector3f vPosition = m_vPosition;
        Math::Vector3f vOrientation;
        vOrientation.x = m_vOrientation.x;
        vOrientation.y = m_vOrientation.y;
        vOrientation.z = m_vOrientation.z;
        if (pAnimBase->m_MotionController.Update(vPosition, vOrientation, (int)(fDeltaTime * 1000.0f)))
        {
            if (m_bAnimatePosition)
            {
                SetPos(vPosition, false);
            }
            else
            {
                OnAnimatedMove(fDeltaTime, vPosition, &pAnimBase->m_MotionController);
            }
            vOrientation.z = 0.0f;
            vOrientation = vOrientation.Normalize();
            SetOrientation(vOrientation);
        }
    }
}

// PC 0x00695A60
float CCObject::GetTargetFadeAlpha()
{
    if (AsCreature() != NULL && g_pAppManager->GetPlayerCreature() == NULL)
    {
        return 1.0f;
    }
    if (m_nTargetFadeState == FADE_STATE_VISIBLE)
    {
        return 1.0f;
    }
    return 0.0f;
}

// PC 0x00695A90
void CCObject::UpdateFade()
{
    if (m_nFadeState == m_nTargetFadeState)
    {
        return;
    }
    float fAlpha = GetFadeAlpha();
    unsigned int nElapsed = GetGameTimer()->m_pClock->GetElapsedMilliseconds();
    if (m_nTargetFadeState == FADE_STATE_VISIBLE)
    {
        if (GetTargetFadeAlpha() > fAlpha)
        {
            m_nFadeState = FADE_STATE_FADING_IN;
            fAlpha = (float)nElapsed / 500.0 + fAlpha;
        }
        else
        {
            fAlpha = GetTargetFadeAlpha();
            m_nFadeState = FADE_STATE_VISIBLE;
        }
    }
    else if (m_nTargetFadeState == FADE_STATE_HIDDEN)
    {
        if (GetTargetFadeAlpha() >= fAlpha)
        {
            fAlpha = GetTargetFadeAlpha();
            m_nFadeState = FADE_STATE_HIDDEN;
            if (m_bRegisteredWithAI)
            {
                g_pAppManager->m_pAIMaster->RemoveObject(this);
                m_bRegisteredWithAI = false;
            }
            RefreshInWorld();
        }
        else
        {
            m_nFadeState = FADE_STATE_FADING_OUT;
            fAlpha = fAlpha - (float)nElapsed / 500.0;
        }
    }
    float fClamped = 0.0f;
    if (fAlpha <= 0.0f || (fClamped = 1.0f, fAlpha >= 1.0f))
    {
        fAlpha = fClamped;
    }
    SetFade(fAlpha, m_bAnimationsPaused);
}

// PC 0x00695C00
void CCObject::SetFadeState(unsigned char nFadeState)
{
    if (this == 0 || m_nFadeMode != FADE_MODE_LOCKED)
    {
        m_nTargetFadeState = nFadeState;
    }
}

// PC 0x00695C20
void CCObject::SetFadeStateImmediate(unsigned char nFadeState)
{
    if (this == 0 || m_nFadeMode != FADE_MODE_LOCKED)
    {
        m_nFadeState = nFadeState;
        m_nTargetFadeState = nFadeState == FADE_STATE_VISIBLE;
        SetFade(GetTargetFadeAlpha(), m_bAnimationsPaused);
    }
}

// PC 0x00695C80
CGameObject* CCObject::GetObjectById(unsigned int nId) const
{
    return g_pAppManager->GetObjectById(nId);
}

// PC 0x00695C90
void CCObject::SetObjectVisible(bool bVisible)
{
    AnimBase* pAnimBase = GetAnimBase();
    if (pAnimBase)
    {
        Graphics::IModel* pModel = pAnimBase->m_pModelHolder->m_pModel;
        if (pModel)
        {
            if (bVisible)
            {
                pModel->SetFlags(Graphics::MODEL_FLAG_VISIBLE);
            }
            else
            {
                pModel->ClearFlags(Graphics::MODEL_FLAG_VISIBLE);
            }
        }
    }
}

// PC 0x00695CD0
CCArea* CCObject::GetArea() const
{
    CGameObject* pArea = 0;
    GameObjectArray* pObjectArray = g_pAppManager->m_pObjectArray;
    if (pObjectArray != NULL)
    {
        pObjectArray->GetGameObject(m_nAreaId, &pArea);
        if (pArea != NULL)
        {
            return pArea->AsArea();
        }
    }
    return 0;
}

// PC 0x00695D10
void CCObject::SetCurrentRoom(CCRoom* pRoom)
{
    int nRoomId = -1;
    if (pRoom)
    {
        nRoomId = pRoom->m_nRoomId;
    }
    if (m_pCurrentRoom != pRoom || nRoomId != m_nCurrentRoomId)
    {
        AnimBase* pAnimBase = m_pAnimBase;
        if (pAnimBase)
        {
            pAnimBase->SetRoom(pRoom);
        }
        m_pCurrentRoom = pRoom;
        m_nCurrentRoomId = nRoomId;
        OnRoomChanged();
    }
}

// PC 0x00695D70
void CCObject::UpdateCurrentRoom()
{
    CCRoom* pRoom = 0;
    CCArea* pArea = GetArea();
    if (pArea)
    {
        Math::Vector3f vOffset(0.0f, 0.0f, GetHeightOffset(0));
        Math::Vector3f vPosition = m_vPosition + vOffset;
        pRoom = pArea->GetRoomAt(vPosition);
    }
    SetCurrentRoom(pRoom);
}

// PC 0x00695DE0
int CCObject::GetAnimationLevelOfDetail() const
{
    int nLevelOfDetail = -1;
    AnimBase* pAnimBase = m_pAnimBase;
    if (pAnimBase != NULL)
    {
        nLevelOfDetail = pAnimBase->m_nLevelOfDetail;
    }
    return nLevelOfDetail;
}

// PC 0x00695E00
bool CCObject::SetLevelOfDetail(int nLevelOfDetail)
{
    bool bChanged = false;
    int nLevel;
    if (GetLodManager()->m_bForceLowDetail)
    {
        nLevel = 0;
    }
    else
    {
        nLevel = nLevelOfDetail;
    }
    AnimBase* pAnimBase = GetAnimBase();
    if (pAnimBase == 0)
    {
        return bChanged;
    }
    return pAnimBase->SetLevelOfDetail(nLevel, !g_pAppManager->m_pGameModeController->IsInCombat());
}

// PC 0x00695E70
int CCObject::ApplyVisualEffect(CGameEffect* pEffect)
{
    VisualEffectParameters Parameters;
    int nTarget;
    GetVisualEffectParameters(pEffect, Parameters, nTarget);
    int nEffectId = pEffect->m_nVisualEffectId;
    return HandleNewVisualEffect(&Parameters, nEffectId, nTarget, 0, 0);
}

// PC 0x00695F20
void CCObject::ApplyEffectsVisual(CGameEffect* pEffect)
{
    CCEffectVisual* pVisual = new CCEffectVisual();
    if (pEffect->m_nDurationType == EFFECT_DURATION_TYPE_INSTANT)
    {
        pVisual->SetInteger(1, pEffect->GetAnimation());
        pVisual->SetInteger(2, pEffect->GetPriority());
        pVisual->SetObject(1, pEffect->m_oidCreator);
    }
    ApplyEffectToObject(EFFECT_DURATION_TEMPORARY, pVisual, 1, 1, 0, -1, 1);
}

// PC 0x00695FE0
void CCObject::RemoveVisualEffects(CGameEffect* pEffect)
{
    int nEffectId = pEffect->m_nDuration;
    int nFirst = pEffect->GetInteger(0);
    int nSecond = pEffect->GetInteger(1);
    int nThird = pEffect->GetInteger(2);
    int nFourth = pEffect->GetInteger(3);
    CCVisualEffectsManager::GetInstance()->RemoveEffects(nEffectId, nFirst, nSecond, nThird, nFourth);
}

// PC 0x00696060
int CCObject::GetNextLoopingAnimation(int nCurrent, int nAnimation)
{
    int nGroup = AnimationTable::GetAnimationGroup(nCurrent);
    int nNext = nAnimation;
    if (nGroup == AnimationTable::GetAnimationGroup(nAnimation) && nGroup != 0 && !IsLoopingAnimation(nAnimation))
    {
        for (int i = 0; i < 5; ++i)
        {
            nNext = AnimationTable::GetNextAnimation(nNext);
            if (IsLoopingAnimation(nNext))
            {
                break;
            }
        }
    }
    return nNext;
}

// PC 0x006960C0
void CCObject::SnapToWalkmesh(int nSearchType, int nFlags)
{
    Graphics::IScene* pScene = GetGraphics()->GetScene();
    Graphics::IWalkmesh* pWalkmesh = pScene->GetWalkmesh();
    if (pWalkmesh == 0)
    {
        return;
    }
    Math::Vector4f vPoint;
    vPoint.x = m_vPosition.x;
    vPoint.y = m_vPosition.y;
    vPoint.z = m_vPosition.z;
    vPoint.w = 1.0f;
    vPoint.z = GetHeightOffset(0) + vPoint.z;
    bool bFound;
    pWalkmesh->SnapPoint(vPoint, nSearchType, nFlags, bFound);
    if (g_pAppManager == 0 || g_pAppManager->m_pGameModeController == 0)
    {
        return;
    }
    int nIndex = g_pAppManager->m_pGameModeController->GetCurrentModeIndex();
    GameModeController* pController = g_pAppManager->m_pGameModeController;
    if (pController->m_pModes[nIndex] == 0 || pController->m_pCamera == 0)
    {
        return;
    }
    Graphics::ICamera* pCamera = (Graphics::ICamera*)pController->m_pCamera;
    Math::Vector3f vCamera(0.0f, 0.0f, 0.0f);
    if (pCamera)
    {
        Math::Vector3f vTarget;
        Math::Vector3f vEye;
        vCamera = *pCamera->GetEye(vEye) + *pCamera->GetTarget(vTarget);
    }
    Math::Plane aPlanes[4];
    Math::Vector3f aCorners[8];
    pWalkmesh->GetBounds(aCorners);
    aPlanes[0].Set(aCorners[0], Math::Vector3f::Cross(aCorners[1] - aCorners[3], aCorners[5] - aCorners[3]));
    aPlanes[1].Set(aCorners[0], Math::Vector3f::Cross(aCorners[2] - aCorners[0], aCorners[4] - aCorners[0]));
    aPlanes[2].Set(aCorners[0], Math::Vector3f::Cross(aCorners[1] - aCorners[0], aCorners[4] - aCorners[0]));
    aPlanes[3].Set(aCorners[3], Math::Vector3f::Cross(aCorners[2] - aCorners[3], aCorners[5] - aCorners[3]));
    float fNearest = FLT_MAX;
    Math::Vector3f vNearest(0.0f, 0.0f, 0.0f);
    for (int i = 0; i < 4; ++i)
    {
        Math::Vector3f vHit(0.0f, 0.0f, 0.0f);
        if (aPlanes[i].Intersect(vCamera, Math::Vector3f(vPoint.x, vPoint.y, vPoint.z), vHit, true))
        {
            float fDistance = Math::Vector3f::Distance(vCamera, vHit);
            if (fNearest > fDistance)
            {
                fNearest = fDistance;
                vNearest = vHit;
            }
        }
    }
    if (fNearest < FLT_MAX)
    {
        Math::Vector4f vSnap;
        vSnap.x = vNearest.x;
        vSnap.y = vNearest.y;
        vSnap.z = vNearest.z;
        vSnap.w = 1.0f;
        bool bSnapped;
        pWalkmesh->SnapPoint(vSnap, nSearchType, nFlags, bSnapped);
    }
}

// PC 0x006964D0
void CCObject::PlayIdleAnimation(bool bForce)
{
    int nAnimation = GetDefaultAnimation();
    if (nAnimation)
    {
        int nCount = 5;
        while (!IsLoopingAnimation(nAnimation) && nCount > 0)
        {
            nAnimation = AnimationTable::GetNextAnimation(nAnimation);
            --nCount;
        }
        if (nAnimation && IsLoopingAnimation(nAnimation))
        {
            PlayAnimation(nAnimation, 1.0f, -1.0f, true);
            SetLoopingAnimation(nAnimation);
        }
    }
    else if (bForce)
    {
        PlayAnimation(1, 1.0f, -1.0f, true);
        SetLoopingAnimation(1);
    }
}

// PC 0x00696590
void CCObject::SetTag(const ECBase::ECString& sTag)
{
    CCCreature* pCreature = AsCreature();
    if (!(sTag == L"player") || (pCreature && pCreature->m_bIsHero == true))
    {
        m_sTag = sTag;
    }
}

// PC 0x006965E0
void CCObject::UpdateHighlight()
{
    if (!IsTargetable() || !IsValid())
    {
        SetHighlightState(0);
        return;
    }
    CCPlaceable* pPlaceable = AsPlaceable();
    if (pPlaceable && pPlaceable->m_bHighlightAlways)
    {
        pPlaceable->SetHighlightState(2);
        return;
    }
    if (g_bHighlightAll)
    {
        SetHighlightState(1);
        return;
    }
    if (m_bHovered || m_bForceHighlight)
    {
        SetHighlightState(1);
        return;
    }
    if (m_bHighlighted)
    {
        SetHighlightState(1);
    }
    else
    {
        SetHighlightState(0);
    }
}

// PC 0x00696690
CommandEventData::CommandEventData()
    : m_vPosition(0.0f, 0.0f, 0.0f)
{
    Reset();
}

// PC 0x006969F0
void CCObject::UpdateAttachedObjects()
{
    for (unsigned int i = 0; i < m_aAttachedObjects.GetSize(); ++i)
    {
        unsigned int nId = m_aAttachedObjects[i];
        CCObject* pObject = (CCObject*)GetObjectById(nId);
        if (pObject)
        {
            pObject->SetPos(m_vPosition, false);
        }
    }
}

// PC 0x00696A60
void CCObject::DestroyObject(int nDelay)
{
    if (!m_bDestroyQueued)
    {
        m_bDestroyQueued = true;
        g_pAppManager->m_pServerAIMaster->AddEventDeltaTime(0, nDelay, m_idSelf.GetValue(), m_idSelf.GetValue(), EVENT_TYPE_DESTROY, 0);
    }
}

// PC 0x00696AB0
void CCObject::ResetAnimationBlends()
{
    Graphics::IModel* pModel = GetModel();
    if (pModel)
    {
        Graphics::IAnimationController* pController = pModel->GetAnimationController();
        if (pController)
        {
            pController->SetParameter(0.0, 256);
            pController->SetParameter(0.0, 1);
            pController->SetParameter(0.0, 65536);
            pController->SetParameter(0.0, 16);
            pController->SetParameter(0.0, 4096);
            pController->SetParameter(0.0, 0);
        }
    }
}

// PC 0x00696B50
void CCObject::QueueOverlayAnimation(int nAnimation, bool bForce, float fSpeed)
{
    AnimBase* pAnimBase = m_pAnimBase;
    if ((pAnimBase->GetAnimationBlendType(nAnimation) == 1 || pAnimBase->GetAnimationBlendType(nAnimation) == 2) &&
        (bForce || m_pAnimBase->GetAnimationTime(nAnimation, 0) == 0.0f))
    {
        m_pAnimBase->PlayAnimation(nAnimation, 1.0f, 0.0f, 1.0f, fSpeed, 0, false);
    }
}

// PC 0x00696BD0
bool CCObject::HandleBlendStartEvent(AnimationEvent* pEvent)
{
    int nAnimation = pEvent->GetAnimationId();
    if (m_pAnimBase->GetAnimationBlendType(nAnimation) != 1 && m_pAnimBase->GetAnimationBlendType(nAnimation) != 2)
    {
        return HandleAnimDoneEvent(pEvent);
    }
    m_pAnimBase->SetAnimationBlend(nAnimation, 0.000001f, 3.0f, 0);
    return true;
}

// PC 0x00696C50
bool CCObject::HandleAnimDoneEvent(AnimationEvent* pEvent)
{
    int nAnimation = pEvent->GetAnimationId();
    bool bLooping = IsLoopingAnimation(nAnimation);
    if (bLooping == true)
    {
        return bLooping;
    }
    if (m_pAnimBase->GetAnimationBlendType(nAnimation) == 1 || m_pAnimBase->GetAnimationBlendType(nAnimation) == 2)
    {
        return HandleAnimStartEvent(pEvent);
    }
    if (nAnimation == GetIdleAnimation())
    {
        if (m_bDeactivatePending)
        {
            SetActive(false);
        }
        else
        {
            PlayAnimation(GetLoopingAnimation(), 1.0f, 3.0f, false);
        }
        m_pAnimBase->m_nMotionType = 0;
        m_pAnimBase->m_bHasTargetPosition = false;
        m_pAnimBase->m_bHasTargetFacing = false;
        m_pAnimBase->m_bMoving = false;
    }
    return true;
}

float GameSpeedEventTransitionTime = 0.1f;

// PC 0x00696D20
bool CCObject::HandleGameSpeedEvent(AnimationEvent* pEvent)
{
    ECBase::ECString sSpeed((const wchar_t*)pEvent->m_nParameter);
    float fSpeed = sSpeed.AsFLOAT();
    if (fSpeed > 0.0f)
    {
        g_pAppManager->SetGameSpeed(fSpeed, GameSpeedEventTransitionTime, m_idSelf.GetValue());
    }
    return true;
}

// PC 0x00696DE0
bool CCObject::HandleVFXInstantEvent(AnimationEvent* pEvent)
{
    ECBase::ECString sVisualEffect((const wchar_t*)pEvent->m_nParameter);
    int nVisualEffect = sVisualEffect.AsINT();
    if (nVisualEffect && CanShowVisualEffects())
    {
        CGameEffect* pEffect = new CGameEffect(EFFECT_TYPE_VISUAL_EFFECT);
        if (pEffect)
        {
            pEffect->m_nDurationType = EFFECT_DURATION_TYPE_INSTANT;
            pEffect->SetInteger(0, nVisualEffect);
            pEffect->m_nDuration = 0;
            pEffect->SetCreator(m_idSelf.GetValue());
            ApplyEffect(pEffect);
            return true;
        }
    }
    return false;
}

// PC 0x00696F00
void CCObject::SetAreaLighting(void* pLighting)
{
    if (pLighting)
    {
        AnimBase* pAnimBase = GetAnimBase();
        if (pAnimBase && pLighting != pAnimBase->GetLighting())
        {
            pAnimBase->SetOwner(pLighting);
            ResetAnimationBlends();
        }
        UpdateCurrentRoom();
    }
}

// PC 0x00696F50
void CCObject::RefreshInWorld()
{
    if (m_pWorldObject == 0)
    {
        DestroyVisualEffects();
        if (m_pAnimBase)
        {
            m_pAnimBase->Reset();
        }
        UpdateCurrentRoom();
    }
}

// PC 0x00696F90
void CCObject::AddToArea(CCArea* pArea, const Math::Vector3f& vPosition, int nReason)
{
    CCArea* pModule = GetCurrentArea();
    BOOL bNewArea = FALSE;
    if (pModule == 0 || pModule != pArea || nReason == 1)
    {
        bNewArea = TRUE;
        RemoveFromArea();
    }
    if (pArea)
    {
        SetPos(vPosition, true);
        if (bNewArea == TRUE)
        {
            m_nAreaId = pArea->m_idSelf.GetValue();
            if (nReason == 1)
            {
                pArea->OnObjectAdded(m_idSelf.GetValue(), false);
            }
            else
            {
                pArea->OnObjectAdded(m_idSelf.GetValue(), true);
            }
            if (IsActive() && m_bInteractive)
            {
                SetAreaLighting(pArea->m_pAreaLighting);
            }
        }
        pArea->AddObject(this, m_nTeamId);
        UpdateVisibility();
        ApplyAllEffects(false);
    }
}

// PC 0x00697060
void CCObject::RemoveFromArea()
{
    CCArea* pModule = GetCurrentArea();
    if (pModule)
    {
        int nTeamId = m_nTeamId;
        m_nAreaId = (unsigned int)-1;
        pModule->RemoveObject(this, nTeamId);
        pModule->OnObjectRemoved(m_idSelf.GetValue());
        RefreshInWorld();
        UpdateVisibility();
    }
}

// PC 0x006970C0
ScriptEventArray::ScriptEventArray()
{
    m_aEvents.SetSize(0);
    m_aEvents.Grow(2);
    for (unsigned int i = 0; i < m_aEvents.m_nSize; ++i)
    {
        m_aEvents.m_pData[i] = 0;
    }
    m_pCommandData = 0;
}

// PC 0x00697150
ScriptEventArray::~ScriptEventArray()
{
    for (unsigned int i = 0; i < m_aEvents.m_nSize; ++i)
    {
        if (m_aEvents[i])
        {
            delete m_aEvents[i];
            m_aEvents[i] = 0;
        }
    }
    if (m_pCommandData)
    {
        delete m_pCommandData;
        m_pCommandData = 0;
    }
}

// PC 0x00697220
AttackImpactData* ScriptEventArray::GetAttackImpact(unsigned int nIndex)
{
    if (nIndex >= 2)
    {
        return 0;
    }
    if (m_aEvents[nIndex] == 0)
    {
        m_aEvents[nIndex] = new AttackImpactData();
    }
    return m_aEvents[nIndex];
}

// PC 0x006972A0
CommandEventData* ScriptEventArray::GetCommandData()
{
    if (m_pCommandData == 0)
    {
        m_pCommandData = new CommandEventData();
    }
    return m_pCommandData;
}

// PC 0x00697310
int CCObject::RunEventScript(CScriptEvent* pEvent, ECBase::ECString* psScript)
{
    CScriptEvent* pPrevious = m_pCurrentEvent;
    m_pCurrentEvent = pEvent;
    int nResult = g_pVirtualMachine->RunScript(psScript, m_idSelf.GetValue(), TRUE, pEvent->m_nEventType);
    m_pCurrentEvent = pPrevious;
    return nResult;
}

// PC 0x00697350
ScriptEventListener* CCObject::FindEventListener(int nEventType)
{
    for (unsigned int i = 0; i < m_aEventListeners.GetSize(); ++i)
    {
        ScriptEventListener* pListener = m_aEventListeners[i];
        if (pListener && pListener->m_nEventType == nEventType)
        {
            return pListener;
        }
    }
    return 0;
}

// PC 0x006973B0
unsigned int CCObject::GetNearestObjectByTag(const ECBase::ECString& sTag, bool bInactive, float fRange, bool* pFound)
{
    unsigned int nNearest = (unsigned int)-1;
    bool bLimited = fRange != 0.0f;
    float fNearest = fRange;
    CCArea* pModule = GetCurrentArea();
    bool bEmpty = true;
    if (pModule && !(ECBase::ECString("") == sTag.CStr()))
    {
        bEmpty = false;
    }
    if (bEmpty)
    {
        return (unsigned int)-1;
    }
    Math::Vector3f vPosition = m_vPosition;
    if (pFound)
    {
        *pFound = false;
    }
    unsigned int nId;
    if (CCArea::GetFirstObjectInModule(nId) == 1)
    {
        do
        {
            CCObject* pObject;
            if (g_pAppManager->m_pObjectArray->GetGameObject(nId, (CGameObject**)&pObject) == GameObjectArray::SUCCESS)
            {
                Math::Vector3f vObject = pObject->m_vPosition;
                BOOL bActive = pObject->IsActive();
                if (bActive || bInactive)
                {
                    bActive = TRUE;
                }
                bool bMatch = false;
                if (bActive == TRUE && pObject->m_nAreaId == pModule->m_idSelf.GetValue() && pObject->m_sTag == sTag.CStr())
                {
                    bMatch = true;
                }
                if (bMatch)
                {
                    if (bLimited)
                    {
                        if (pFound)
                        {
                            *pFound = true;
                        }
                        if (fNearest < (vObject - vPosition).Length())
                        {
                            continue;
                        }
                    }
                    fNearest = (vObject - vPosition).Length();
                    nNearest = pObject->m_idSelf.GetValue();
                    bLimited = true;
                }
            }
        }
        while (CCArea::GetNextObjectInModule(nId) == 1);
    }
    return nNearest;
}

// PC 0x006976B0
bool CCObject::StartConversation(unsigned int nTarget, const ECBase::ECString& sConversation)
{
    if (m_bActive && !IsDead())
    {
        ECBase::ECString sResource;
        if (sConversation.IsEmpty())
        {
            GetDefaultConversation(sResource);
        }
        else
        {
            sResource = sConversation;
        }
        void* pConversation = CConversationManager::CreateConversation(m_idSelf.GetValue(), nTarget, sResource, 0);
        if (pConversation)
        {
            GameModeController::PushMode(4, 1, pConversation);
            return true;
        }
    }
    return false;
}

// PC 0x006977C0
void CCObject::OnEffectApplied(CGameEffect* pEffect)
{
    if (m_pEffectsList)
    {
        CGameEffect* pCurrent = GetCurrentVisualEffect();
        BOOL bReplace;
        if (pCurrent == 0 || (bReplace = TRUE, pEffect->m_nDurationType != EFFECT_DURATION_TYPE_INSTANT) || pEffect->GetPriority() < pCurrent->GetPriority())
        {
            bReplace = FALSE;
        }
        if (pEffect->GetPriority() > 0 && (!CGameEffect::IsEffectTypeActive(32) || bReplace))
        {
            ApplyEffectsVisual(pEffect);
        }
    }
}

// PC 0x00697830
int CCObject::HandleNewVisualEffect(void* pVisualEffect, int nEffectId, int nTarget, const Math::Vector3f* pSource, const Math::Vector3f* pTarget)
{
    CCArea* pArea = GetArea();
    bool bVisible = HasSkeleton() || AsPlaceable();
    if (pArea == 0 || pArea->m_bLoading || !bVisible)
    {
        return nEffectId;
    }
    ((CCEffectVisual*)pVisualEffect)->m_nOwner = m_idSelf.GetValue();
    return CCVisualEffectsManager::GetInstance()->HandleNewVFX(pVisualEffect, nEffectId, nTarget, 0, 0, 0);
}

// PC 0x006978C0
void CCObject::DestroyVisualEffects()
{
    RemoveEffectsOnDestroy();
    unsigned int nId = m_idSelf.GetValue();
    CCVisualEffectsManager::GetInstance()->RemoveObjectEffects(nId, 0);
}

// PC 0x006978F0
void CCObject::ApplyVisualEffectsOnActivate()
{
    ApplyAllEffects(false);
    PlayIdleAnimation(false);
    if (m_pEffectsList)
    {
        CGameEffect* pCurrent = GetCurrentVisualEffect();
        if (pCurrent)
        {
            ApplyEffectsVisual(pCurrent);
        }
    }
}

// PC 0x00697930
void CCObject::OnRoomChanged()
{
    unsigned int nId = m_idSelf.GetValue();
    if (nId == g_pAppManager->GetPlayerCreatureId())
    {
        CCArea* pArea = GetCurrentArea();
        if (pArea)
        {
            pArea->UpdatePlayerRoom(m_pCurrentRoom);
        }
    }
}

// PC 0x00697970
void CCObject::SetVisibleAttribute(bool bVisible)
{
    m_attrVisible.Get() = bVisible;
    m_attrVisible.Notify();
}

// PC 0x006979A0
void CCObject::UpdatePlotIcon()
{
    ECBase::ECString sIcon(L"Default");
    if (m_bInteractive && g_pPlotManager && g_pPlotManager->m_attrEnabled.Get() && g_pAppManager->IsPlotIconDisplayEnabled())
    {
        if (g_pAppManager->GetParty()->IsMember(m_idSelf.GetValue()) == 0)
        {
            if (m_bPlotDestination)
            {
                sIcon = L"PlotDestination";
            }
            else if (m_bPlotGiver)
            {
                sIcon = L"PlotGiver";
            }
        }
    }
    FloatyManager::GetInstance()->SetPlotIcon(this, sIcon);
}

// PC 0x00697AE0
void CCObject::OnPositionChanged(const Math::Vector3f& vOldPosition, bool bTeleport)
{
    UpdateAttachedObjects();
    if (m_pAnimBase)
    {
        m_pAnimBase->SetGroundNormal(m_vPosition);
    }
    CCArea* pArea = GetCurrentArea();
    if (pArea)
    {
        pArea->UpdatePositionInObjectsArray(this);
    }
    m_attrPositionX.Set(m_vPosition.x);
    m_attrPositionY.Set(m_vPosition.y);
}

// PC 0x00697B50
bool CCObject::ReadDataFromGFF(MutableGFFStructInstance& gff, int nVersion)
{
    MutableGFFStruct gffStruct(gff);
    SetPos(gffStruct.GetVector3(GFF_FIELD_POSITION, m_vPosition), false);
    m_qOrientation = gffStruct.GetQuaternion(GFF_FIELD_ORIENTATION, m_qOrientation);
    SetOrientation(m_qOrientation.GetDirection());
    return true;
}

// PC 0x00697C90
void CCObject::AnimationUpdate(float fDeltaTime)
{
    if (!m_bActive)
    {
        return;
    }
    AnimatePositionAndOrientation(fDeltaTime);
    if (GetIdleAnimation() == 0)
    {
        return;
    }
    if (m_aFireAndForgetOverlays.GetSize() != 0)
    {
        for (int i = m_aFireAndForgetOverlays.GetSize() - 1; i >= 0; --i)
        {
            OverlayAnimation* pOverlay = m_aFireAndForgetOverlays[i];
            if (pOverlay)
            {
                if (pOverlay->m_nState == 0 && m_pAnimBase)
                {
                    m_pAnimBase->PlayAnimation(pOverlay->m_nAnimation, pOverlay->m_fSpeed, 0.0f, 1.0f, 1.0f, 0, true);
                    pOverlay->m_nState = 1;
                }
                else if (pOverlay->m_nState == 1)
                {
                    pOverlay->m_nTimeRemaining += (int)(fDeltaTime * -1000.0f);
                    if (pOverlay->m_nTimeRemaining < 0)
                    {
                        pOverlay->m_nState = 0;
                        m_aFireAndForgetOverlays.RemoveAt(i);
                        delete pOverlay;
                    }
                }
            }
        }
    }
    if (m_aLoopingOverlays.GetSize() != 0)
    {
        for (int i = m_aLoopingOverlays.GetSize() - 1; i >= 0; --i)
        {
            OverlayAnimation* pOverlay = m_aLoopingOverlays[i];
            if (pOverlay)
            {
                if (pOverlay->m_nState == 0 && m_pAnimBase)
                {
                    m_pAnimBase->PlayAnimation(pOverlay->m_nAnimation, pOverlay->m_fSpeed, 0.0f, 1.0f, 1.0f, 0, true);
                    pOverlay->m_nState = 1;
                    pOverlay->m_nTimeRemaining = pOverlay->m_nDuration;
                }
                else if (pOverlay->m_nState == 1)
                {
                    if (pOverlay->m_nTimeRemaining != -1)
                    {
                        pOverlay->m_nTimeRemaining -= (int)(fDeltaTime * 1000.0f);
                    }
                    if (pOverlay->m_nTimeRemaining < 0 && m_pAnimBase)
                    {
                        m_pAnimBase->StopAnimation(pOverlay->m_nAnimation);
                        pOverlay->m_nState = 0;
                        m_aLoopingOverlays.RemoveAt(i);
                        delete pOverlay;
                    }
                }
            }
        }
    }
}

// PC 0x00697EE0
void CCObject::SaveDataToGFF(MutableGFFStructInstance& gff)
{
    CGameObject::SaveDataToGFF(gff);
    gff.WriteVector3(GFF_FIELD_POSITION, m_vPosition);
    if (gff.HasField(GFF_FIELD_ORIENTATION))
    {
        Math::Quaternionf qOrientation;
        if (GetAnimBase())
        {
            qOrientation = GetAnimBase()->GetOrientation();
        }
        else
        {
            qOrientation = Math::Quaternionf::FromAngles(Math::Vector3f::GetFacing(m_vOrientation), Math::Vector3f::GetPitch(m_vOrientation), 0.0f);
        }
        gff.WriteQuaternion(GFF_FIELD_ORIENTATION, qOrientation);
    }
    if (gff.HasField(GFF_FIELD_LOOPING_ANIMATION) && GetAnimBase())
    {
        int nLoopingAnimation = GetAnimBase()->m_nLoopingAnimation;
        gff.WriteInt(GFF_FIELD_LOOPING_ANIMATION, nLoopingAnimation);
    }
    if (SEffectsHolder::HasEffectsToSave(gff))
    {
        SEffectsHolder::SaveEffects(gff);
    }
    if (gff.HasField(GFF_FIELD_ACTIVE))
    {
        unsigned char nActive = 1;
        if (!m_bActive || m_bDeactivatePending)
        {
            nActive = 0;
        }
        gff.WriteByte(GFF_FIELD_ACTIVE, nActive);
    }
    if (gff.HasField(GFF_FIELD_IMMORTAL))
    {
        unsigned char nImmortal = (unsigned char)m_bImmortal;
        gff.WriteByte(GFF_FIELD_IMMORTAL, nImmortal);
    }
    if (gff.HasField(GFF_FIELD_PLOT))
    {
        unsigned char nPlot = m_bPlot;
        gff.WriteByte(GFF_FIELD_PLOT, nPlot);
    }
    ECBase::ECString sTemplate(m_sTemplateResRef);
    int nCommand = 0;
    if (gff.HasField(GFF_FIELD_TAG_LIST))
    {
        gff.WriteString(GFF_FIELD_TAG_LIST, sTemplate);
    }
    if (CVariableTable::HasVariables(gff))
    {
        CVariableTable::SaveVariables(gff);
    }
    if (m_bScriptSet && gff.HasField(GFF_FIELD_SCRIPT))
    {
        gff.WriteString(GFF_FIELD_SCRIPT, m_sScript);
    }
    if (gff.HasField(GFF_FIELD_NAME))
    {
        const GFFField* pField = gff.GetField(GFF_FIELD_NAME);
        if (pField)
        {
            if (pField->m_Type.m_nType == GFF_TYPE_RESOURCE)
            {
                const TlkString& lsName = m_attrName.Get();
                if (lsName.m_bHasString)
                {
                    gff.WriteString(GFF_FIELD_NAME, lsName.GetString());
                }
            }
            else
            {
                gff.WriteTlkString(GFF_FIELD_NAME, m_attrName.Get());
            }
        }
    }
    ECBase::ECString sTag(m_sTag);
    if (sTag == L"player")
    {
        sTag = L"";
    }
    gff.WriteString(GFF_FIELD_TAG, sTag);
    if (g_pAppManager->GetModule()->m_pSaveGame)
    {
        if (gff.HasField(GFF_FIELD_COMMAND_LIST))
        {
            MutableGFFList<MutableGFFStructInstance> list = gff.GetList(GFF_FIELD_COMMAND_LIST);
            if (list.m_pAllocation)
            {
                list.SetListSize(m_lstCommands.GetCount());
                if (m_lstCommands.GetCount())
                {
                    for (ECBase::ECLinkedList<CSAICommand*>::Iterator it = m_lstCommands.Begin(); it != m_lstCommands.End(); ++nCommand)
                    {
                        CSAICommand* pCommand = *it;
                        MutableGFFStructInstance element = list.GetElement(nCommand);
                        if (pCommand && element.m_pAllocation)
                        {
                            pCommand->SaveToGFF(0, 0, element);
                        }
                        ++it;
                    }
                }
            }
        }
        if (gff.HasField(GFF_FIELD_CURRENT_COMMAND))
        {
            MutableGFFStructInstance current = gff.GetStruct(GFF_FIELD_CURRENT_COMMAND);
            if (current.m_pAllocation)
            {
                if (m_pSubActionQueue)
                {
                    CSAICommand::SaveCurrentCommand(current);
                }
                else
                {
                    CSAICommand::SaveCurrentCommand(current);
                }
            }
        }
    }
    else
    {
        if (gff.HasField(GFF_FIELD_COMMAND_LIST))
        {
            MutableGFFList<MutableGFFStructInstance> list = gff.GetList(GFF_FIELD_COMMAND_LIST);
            if (list.m_pAllocation)
            {
                list.SetListSize(0);
            }
        }
        if (gff.HasField(GFF_FIELD_CURRENT_COMMAND))
        {
            MutableGFFStructInstance current = gff.GetStruct(GFF_FIELD_CURRENT_COMMAND);
            if (current.m_pAllocation)
            {
                CSAICommand::SaveCurrentCommand(current);
            }
        }
    }
}

// PC 0x006983A0
void CCObject::RemoveEventListener(int nListener, int nEventType)
{
    ScriptEventListener* pListener = FindEventListener(nEventType);
    if (pListener)
    {
        pListener->m_aListeners.Remove(nListener);
    }
}

// PC 0x006983D0
void CCObject::RemoveAttachedObject(unsigned int nId)
{
    if (m_aAttachedObjects.GetSize() != 0)
    {
        m_aAttachedObjects.Remove(nId);
    }
}

// PC 0x00698490
static bool IsEventScripted(int nEventType)
{
    ScriptEventInfo info = ScriptEventTable::GetEventInfo(nEventType);
    int nDisabled = 0;
    ScriptEventTable::GetDisabled(info, nDisabled);
    return nDisabled == 0;
}

// PC 0x006984F0
ECBase::ECLinkedList<unsigned int>* CCObject::GetProjectileQueue()
{
    if (m_pProjectileQueue)
    {
        return m_pProjectileQueue;
    }
    m_pProjectileQueue = new ECBase::ECLinkedList<unsigned int>(0);
    return m_pProjectileQueue;
}

// PC 0x006985A0
bool CCObject::HandleProjectileFireEvent(AnimationEvent* pEvent)
{
    unsigned int nTarget = GetProjectileQueue()->PopHead();
    CCProjectile* pProjectile = g_pAppManager->GetProjectileById(nTarget);
    if (pProjectile)
    {
        pProjectile->m_nState = PROJECTILE_STATE_FIRED;
        if (pProjectile->m_bNotifyOwner)
        {
            OnProjectileFired();
        }
    }
    return true;
}

// PC 0x006985F0
void CCObject::ProcessEventWithScript(CScriptEvent** ppEvent, const ECBase::ECString& sScript)
{
    if (*ppEvent == 0)
    {
        return;
    }
    CScriptEvent* pCreated = 0;
    BOOL bScripted = IsEventScripted((*ppEvent)->m_nEventType);
    CScriptEvent* pEvent = *ppEvent;
    if (bScripted && !sScript.IsEmpty())
    {
        CScriptEvent* pPrevious = m_pCurrentEvent;
        m_pCurrentEvent = pEvent;
        if ((*ppEvent)->m_nTarget == (unsigned int)-1)
        {
            (*ppEvent)->m_nTarget = m_idSelf.GetValue();
        }
        int nEventType = (*ppEvent)->m_nEventType;
        g_pVirtualMachine->RunScript(const_cast<ECBase::ECString*>(&sScript), m_idSelf.GetValue(), TRUE, nEventType);
        CScriptEvent::OnEventProcessed(*ppEvent);
        ScriptEventListener* pListener = FindEventListener((*ppEvent)->m_nEventType);
        if (pListener)
        {
            ECBase::ECDynArray<unsigned int>* pListeners = &pListener->m_aListeners;
            if (pListeners)
            {
                unsigned int i = 0;
                if (pListeners->GetSize())
                {
                    do
                    {
                        unsigned int* pId = &(*pListeners)[i];
                        CGameObject* pObject = g_pAppManager->GetGameObjectById(*pId);
                        if (pObject && IsEventScripted(EVENT_TYPE_LISTENER) == 1)
                        {
                            pCreated = new CScriptEvent();
                            pCreated->m_nEventType = EVENT_TYPE_LISTENER;
                            pCreated->m_nCaller = m_idSelf.GetValue();
                            if (pObject->AsObject())
                            {
                                CCObject* pListenerObject = pObject->AsObject();
                                pListenerObject->m_pCurrentItemEvent = *ppEvent;
                                pListenerObject->ProcessScriptEvent(&pCreated);
                                pListenerObject->m_pCurrentItemEvent = 0;
                            }
                            else if (pObject->m_nObjectType == C_OBJECT_TYPE_AREA)
                            {
                                CCArea* pArea = pObject->AsArea();
                                pArea->m_pCurrentEvent = *ppEvent;
                                pArea->ProcessScriptEvent(pCreated);
                                pArea->m_pCurrentEvent = 0;
                            }
                            else if (pObject->m_nObjectType == C_OBJECT_TYPE_MODULE)
                            {
                                CCModule* pModule = pObject->AsModule();
                                pModule->m_pCurrentEvent = *ppEvent;
                                pModule->ProcessScriptEvent(pCreated);
                                pModule->m_pCurrentEvent = 0;
                            }
                        }
                        ++i;
                    }
                    while (i < pListeners->GetSize());
                }
            }
        }
        if (*ppEvent)
        {
            delete *ppEvent;
            *ppEvent = 0;
        }
        m_pCurrentEvent = pPrevious;
    }
    else if (pEvent)
    {
        delete pEvent;
        *ppEvent = 0;
    }
}

// PC 0x00698850
void CCObject::FireDamagedEvent(bool bCritical, int nDamage, int nSource, int nEffect, bool bImmediate)
{
    CCArea* pArea = GetArea();
    CScriptEvent* pEvent = 0;
    if (pArea == 0 || !pArea->m_bLoading)
    {
        unsigned int nId = m_idSelf.Get();
        if (IsEventScripted(EVENT_TYPE_DAMAGED - (bCritical != 0)) == 1)
        {
            pEvent = new CScriptEvent();
            pEvent->m_nEventType = EVENT_TYPE_DAMAGED - (bCritical != 0);
            pEvent->m_nCaller = nDamage;
            pEvent->m_nTarget = nSource;
            pEvent->SetInteger(0, nEffect);
            pEvent->SetObjectID(0, nId);
            if (bImmediate)
            {
                HandleEvent(EVENT_TYPE_SCRIPT, (void*)nSource, pEvent, 0, 0);
            }
            else
            {
                g_pAppManager->m_pServerAIMaster->AddEventDeltaTime(0, 0, nSource, nId, EVENT_TYPE_SCRIPT, pEvent);
            }
        }
    }
}

// PC 0x00698960
void CCObject::ProcessScriptEvent(CScriptEvent** ppEvent)
{
    if (*ppEvent)
    {
        ECBase::ECString sScript;
        if (g_pRules)
        {
            C2DASource* pEngineEvents = g_pRules->m_p2DArrays->Get2DA(TWODA_ENGINEEVENTS);
            if (pEngineEvents)
            {
                pEngineEvents->GetString((*ppEvent)->m_nEventType, TWODA_COLUMN_SCRIPT, sScript);
            }
        }
        if (sScript.IsEmpty())
        {
            if ((*ppEvent)->m_sScript.IsEmpty())
            {
                sScript = m_sScript;
            }
            else
            {
                sScript = (*ppEvent)->m_sScript;
            }
        }
        ProcessEventWithScript(ppEvent, sScript);
    }
}

// PC 0x00698A50
void CCObject::HandleEvent(int nEvent, void* pSource, void* pData, int nParam1, int nParam2)
{
    switch (nEvent)
    {
    case EVENT_TYPE_RUN_SITUATION:
    case EVENT_TYPE_RUN_SITUATION_DELAYED:
        if (pData)
        {
            g_pVirtualMachine->RunScriptSituation(pData, m_idSelf.GetValue(), TRUE);
        }
        break;
    case EVENT_TYPE_PLAY_ANIMATION:
        PlayAnimation((int)pData, 1.0f, -2.0f, true);
        break;
    case EVENT_TYPE_ANIMATION:
        HandleAnimationEvent((AnimationEvent*)pData, false);
        break;
    case EVENT_TYPE_SCRIPT:
        ProcessScriptEvent((CScriptEvent**)&pData);
        break;
    case EVENT_TYPE_TIMER:
    case EVENT_TYPE_HEARTBEAT:
        if (pData && ((CScriptEvent*)pData)->GetObjectID(0) == (unsigned int)pSource)
        {
            g_pVirtualMachine->RunScript((ECBase::ECString*)((CScriptEvent*)pData)->GetInteger(0), m_idSelf.GetValue(), TRUE, -1);
        }
        break;
    case EVENT_TYPE_SET_CURRENT_EVENT:
        m_pCurrentEvent = (CScriptEvent*)pData;
        break;
    case EVENT_TYPE_DESTROY:
        if (m_bDestroyOnRemove)
        {
            RemoveFromArea();
            delete this;
        }
        break;
    case EVENT_TYPE_APPLY_EFFECT:
        ApplyEffect((CGameEffect*)pData);
        break;
    case EVENT_TYPE_REMOVE_EFFECT:
        if (pData)
        {
            RemoveEffectById(((CScriptEvent*)pData)->m_nEventType);
        }
        break;
    case EVENT_TYPE_REMOVE_FROM_AREA:
        RemoveFromArea();
        break;
    }
}

// PC 0x00698C70
void CCObject::AddAttachedObject(unsigned int nId)
{
    if (nId != (unsigned int)-1)
    {
        if (m_aAttachedObjects.Find(nId) == -1)
        {
            m_aAttachedObjects.Add(nId);
        }
        CCObject* pObject = (CCObject*)GetObjectById(nId);
        if (pObject)
        {
            pObject->m_nAttachParent = m_idSelf.GetValue();
        }
    }
}

// PC 0x00698CD0
void CCObject::SetActive(bool bActive)
{
    if (bActive && m_bActive && m_bDeactivatePending)
    {
        m_bDeactivatePending = false;
        return;
    }
    bool bChanged = m_bActive != bActive;
    m_bActive = bActive;
    m_bDeactivatePending = false;
    if (bChanged)
    {
        if (m_bPlotDestination)
        {
            g_pAppManager->GetJournal()->RefreshPlotDestinations();
        }
        if (m_bPlotGiver)
        {
            g_pAppManager->GetJournal()->RefreshPlotGivers();
        }
    }
    UpdateVisibility();
    if (bActive)
    {
        if (!m_bAlwaysUpdate || g_pAppManager->IsObjectUpdating(m_idSelf.GetValue()))
        {
            SetInteractive(true);
        }
    }
    else
    {
        SetInteractive(false);
    }
    if (m_bAlwaysUpdate)
    {
        if (bActive)
        {
            unsigned int nId = m_idSelf.GetValue();
            if (s_aAlwaysUpdateObjects.Find(nId) == -1)
            {
                s_aAlwaysUpdateObjects.Add(nId);
            }
            s_fAlwaysUpdateTime = -1.0f;
        }
        else
        {
            SetLevelOfDetail(3);
            unsigned int nId = m_idSelf.GetValue();
            s_aAlwaysUpdateObjects.Remove(nId);
        }
    }
    if (bChanged)
    {
        if (m_pEffectContext)
        {
            SEffectsHolder::RefreshEffects();
        }
        if (bActive)
        {
            ApplyVisualEffectsOnActivate();
        }
        else
        {
            DestroyVisualEffects();
            SEffectsHolder::HideEffects();
            ClearObjectEffects(1, 1);
        }
    }
}

// PC 0x00698E50
void CCObject::SetAlwaysUpdate(bool bAlwaysUpdate)
{
    m_bAlwaysUpdate = bAlwaysUpdate;
    if (!bAlwaysUpdate || !IsActive())
    {
        unsigned int nId = m_idSelf.GetValue();
        s_aAlwaysUpdateObjects.Remove(nId);
    }
    else
    {
        unsigned int nId = m_idSelf.GetValue();
        if (s_aAlwaysUpdateObjects.Find(nId) == -1)
        {
            s_aAlwaysUpdateObjects.Add(nId);
        }
    }
}

// PC 0x00698ED0
bool CCObject::LoadDataFromGFF(MutableGFFStructInstance& gff)
{
    if (gff.m_pAllocation == 0)
    {
        return false;
    }
    MutableGFFStruct gffStruct(gff);
    SetPos(gffStruct.GetVector3(GFF_FIELD_POSITION, m_vPosition), false);
    if (gff.HasField(GFF_FIELD_ORIENTATION))
    {
        m_qOrientation = gffStruct.GetQuaternion(GFF_FIELD_ORIENTATION, m_qOrientation);
        SetOrientation(m_qOrientation.GetDirection());
    }
    if (gff.HasField(GFF_FIELD_LOOPING_ANIMATION))
    {
        if (GetAnimBase())
        {
            int nDefault = 0;
            int nAnimation = gff.ReadInt(GFF_FIELD_LOOPING_ANIMATION, nDefault);
            GetAnimBase()->m_nLoopingAnimation = nAnimation;
            ECBase::ECString sBlendTree(L"Default");
            ECBase::ECString sOverlay(L"Default");
            GetAnimBase()->StartAnimation(nAnimation, 1.0f, 2.5f, 0.0f, sBlendTree, sOverlay, true);
        }
    }
    if (SEffectsHolder::HasEffectsToSave(gff))
    {
        SEffectsHolder::LoadEffects(0, 0, gff);
    }
    if (gff.HasField(GFF_FIELD_ACTIVE))
    {
        unsigned char nActive = m_bActive;
        m_bActive = gff.ReadByte(GFF_FIELD_ACTIVE, nActive) != 0;
    }
    if (gff.HasField(GFF_FIELD_IMMORTAL))
    {
        unsigned char nImmortal = (unsigned char)m_bImmortal;
        m_bImmortal = gff.ReadByte(GFF_FIELD_IMMORTAL, nImmortal) != 0;
    }
    if (gff.HasField(GFF_FIELD_PLOT))
    {
        unsigned char nPlot = m_bPlot;
        m_bPlot = gff.ReadByte(GFF_FIELD_PLOT, nPlot) != 0;
    }
    if (CVariableTable::HasVariables(gff))
    {
        CVariableTable::LoadVariables(gff, 0, 1);
    }
    if (gff.HasField(GFF_FIELD_SCRIPT))
    {
        BOOL bFound = FALSE;
        ECBase::ECString sScript = gff.ReadString(GFF_FIELD_SCRIPT, bFound);
        if (!sScript.IsEmpty() && m_sScript != sScript)
        {
            m_sScript = sScript;
            m_bScriptSet = true;
        }
    }
    if (gff.HasField(GFF_FIELD_NAME))
    {
        const GFFField* pField = gff.GetField(GFF_FIELD_NAME);
        if (pField)
        {
            if (pField->m_Type.m_nType == GFF_TYPE_RESOURCE)
            {
                ECBase::ECString sDefault(L"Default");
                ECBase::ECString sName = gff.ReadString(GFF_FIELD_NAME, sDefault);
                if (!sName.IsEmpty())
                {
                    SetName(sName);
                }
            }
            else
            {
                TlkString lsName;
                lsName = gff.ReadTlkString(GFF_FIELD_NAME, lsName);
                SetName(lsName);
            }
        }
    }
    ECBase::ECString sTag;
    if (gff.HasField(GFF_FIELD_TAG_LIST))
    {
        BOOL bFound = FALSE;
        sTag = gff.ReadString(GFF_FIELD_TAG_LIST, bFound);
    }
    sTag = m_sTag;
    BOOL bFound = FALSE;
    ECBase::ECString sGFFTag = gff.ReadString(GFF_FIELD_TAG, bFound);
    if (sGFFTag.IsEmpty())
    {
        sGFFTag = sTag;
    }
    if (m_sTag != sGFFTag)
    {
        SetTag(sGFFTag);
    }
    m_nTeamId = gff.ReadInt(GFF_FIELD_TEAM, m_nTeamId);
    if (gff.HasField(GFF_FIELD_INTERACT_RADIUS))
    {
        m_fInteractRadius = gff.ReadFloat(GFF_FIELD_INTERACT_RADIUS, m_fInteractRadius);
    }
    if (g_pAppManager->GetModule()->m_bLoadingSaveGame)
    {
        if (gff.HasField(GFF_FIELD_COMMAND_LIST))
        {
            MutableGFFList<MutableGFFStructInstance> list = gff.GetList(GFF_FIELD_COMMAND_LIST);
            if (list.m_pAllocation && list.GetListSize())
            {
                CSCommandHandler* pCommandHandler = g_pAppManager->m_pServerAIMaster->m_pCommandHandler;
                for (unsigned int i = 0; i < list.GetListSize(); ++i)
                {
                    MutableGFFStructInstance element = list.GetElement(i);
                    if (element.m_pAllocation)
                    {
                        CSAICommand* pCommand = CSAICommand::Create(pCommandHandler);
                        if (pCommand->LoadFromGFF(0, 0, element))
                        {
                            m_lstCommands.AddTail(pCommand);
                        }
                        else
                        {
                            CSAICommand::Destroy(&pCommand);
                        }
                    }
                }
            }
        }
        if (gff.HasField(GFF_FIELD_CURRENT_COMMAND) && m_pSubActionQueue)
        {
            MutableGFFStructInstance current = gff.GetStruct(GFF_FIELD_CURRENT_COMMAND);
            if (current.m_pAllocation)
            {
                CSAICommand::LoadCurrentCommand(current);
            }
        }
    }
    return true;
}

// PC 0x00699670
CCObject::CCObject(unsigned char nObjectType, unsigned int nId)
    : CGameObject(nObjectType, nId)
    , m_nCurrentRoomId(-1)
    , m_pAnimBase(0)
    , m_pEffectsList(0)
{
    ECBase::ECString sEmpty;
    m_attrTag.SetDataPointer(&m_sTag);
    m_nAttachParent = (unsigned int)-1;
    m_vPosition = Math::Vector3f(0.0f, 0.0f, 0.0f);
    m_vOrientation = Math::Vector3f(0.0f, 0.0f, 0.0f);
    m_qOrientation = Math::Quaternionf(0.0f, 0.0f, 0.0f, 1.0f);
    m_fAppliedFadeAlpha = 0.0f;
    m_bAnimationsPaused = false;
    m_bAppliedAnimationsPaused = false;
    m_fAnimationSpeedScale = 1.0f;
    m_bInteractive = false;
    m_fAppliedAnimationSpeedScale = 0.0f;
    m_vGroundNormal = Math::Vector3f(0.0f, 0.0f, 0.0f);
    m_nFadeMode = 0;
    m_fSelectionRadius = 0.0f;
    m_bSelectable = false;
    m_bSelectionLocked = true;
    m_nSelectionFlags = 0;
    m_bPositionUpdatePending = false;
    m_nAreaId = GameObjectArray::INVALIDOBJID;
    m_bAnimBaseCreated = false;
    m_bPlotDestination = false;
    m_bPlotGiver = false;
    m_pLastCommand = NULL;
    m_fInteractRadius = 0.0f;
    m_fFadeAlpha = 0.0f;
    m_pCurrentRoom = 0;
    m_nPreConversationWeaponState = 0;
    m_nPreConversationLevelOfDetail = -1;
    m_bTargetable = true;
    m_bHighlightable = false;
    m_bHighlighted = false;
    m_bHovered = false;
    m_bForceHighlight = false;
    m_bRegisteredWithAI = false;
    m_vPosition = Math::Vector3f(0.0f, 0.0f, 0.0f);
    m_vOrientation = Math::Vector3f(0.0f, 1.0f, 0.0f);
    m_pEffectsList = new CEffectsList();
    m_pProjectileQueue = 0;
    m_nFadeState = FADE_STATE_HIDDEN;
    m_nTargetFadeState = FADE_STATE_HIDDEN;
    m_fFadeTime = 0.0f;
    m_vGroundNormal = Math::Vector3f(0.0f, 0.0f, 1.0f);
    m_fGroundZ = 0.0f;
    m_bGroundDataValid = false;
    m_nOverlayCount = 0;
    m_fSelectionScale = 1.0f;
    m_pEffectContext = new CEffectContext();
    m_pAttachParent = 0;
    m_pWorldObject = 0;
    m_bAlwaysUpdate = false;
    m_nSelectionMode = 2;
    m_bDeactivatePending = false;
    m_idSelf.Set(g_pAppManager->m_pObjectArray->AddObject(m_idSelf.GetValue(), this));
    m_bDestroyOnRemove = true;
    m_bDestroyQueued = false;
    m_nAILevel = -1;
    m_bAILevelOverridden = FALSE;
    m_nLastHostileActor = (unsigned int)-1;
    m_bPlot = false;
    m_pCurrentEvent = 0;
    m_pCurrentItemEvent = 0;
    m_bGroupOverridden = FALSE;
    m_bGroupForceHostile = FALSE;
    m_nGroupId = -1;
    m_nTeamId = -1;
    m_nOriginalTeamId = -1;
    m_bImmortal = FALSE;
    m_pSubActionQueue = new CSAISubActionQueue();
    m_nCommandResult = 0x80000000;
    m_bActive = true;
    m_bForceVisible = false;
    m_nInteractionType = 0;
    m_attrVisible.Set(false);
    m_bScriptSet = false;
    RegisterMember(L"ID", &m_idSelf);
    m_attrTag.SetDataPointer(&m_sTag);
    RegisterMember(L"Tag", &m_attrTag);
    RegisterMember(L"Name", &m_attrName);
    RegisterMember(L"WorldPositionX", &m_attrPositionX);
    RegisterMember(L"WorldPositionY", &m_attrPositionY);
    RegisterMember(L"WorldOrientationY", &m_attrFacing);
    RegisterMember(L"MapNoteVisible", &m_attrVisible);
    m_bAnimatePosition = false;
}

// PC 0x00699EB0
void CCObject::SetFacing(float fFacing)
{
    float fAngle = -fFacing * 0.017453292;
    Math::Vector3f vOrientation;
    vOrientation.x = sinf(fAngle);
    vOrientation.y = cosf(fAngle);
    vOrientation.z = 0.0f;
    SetOrientation(vOrientation);
}

// PC 0x00699F20
SmartData::IAttribute* CCObject::GetAttributes()
{
    return SmartObject::GetAttributeInterface();
}

// PC 0x00699F30
void CCObject::PlayEffectAnimation(int nAnimation)
{
    PlayAnimation(nAnimation, 1.0f, -2.0f, true);
}

// PC 0x00699F60
void CCObject::SetAnimationSpeedScale(float fScale)
{
    m_fAnimationSpeedScale = fScale;
}

// PC 0x00699F70
unsigned short CCObject::GetSoundSetEntry(int nEntry) const
{
    return 0;
}

// PC 0x00699F80
void CCObject::SetName(const TlkString& lsName)
{
    m_attrName.Set(lsName);
}

// PC 0x00699FA0
bool CCObject::IsActive() const
{
    return m_bActive && !m_bDeactivatePending;
}

// PC 0x00699FC0
void CCObject::SetScriptLock(int nLock)
{
    m_nAILevel = nLock;
}

// PC 0x00699FD0
void CCObject::SetPlot(bool bPlot)
{
    m_bPlot = bPlot;
}

// PC 0x00699FE0
void CCObject::SetImmortal(BOOL bImmortal)
{
    m_bImmortal = bImmortal;
}

// PC 0x00699FF0
void CCObject::SetGroupId(int nGroupId)
{
    m_nGroupId = nGroupId;
}

// PC 0x0069A000
AnimBase* CCObject::GetAnimBase() const
{
    return m_pAnimBase;
}

// PC 0x0069A010
void CCObject::ClearAnimatePosition()
{
    m_bAnimatePosition = false;
}

// PC 0x0069A020
bool CCObject::IsTargetableFlagSet() const
{
    return m_bTargetable;
}

// PC 0x0069A030
float CCObject::GetHeightOffset(int nSpace) const
{
    return 0.0f;
}

// PC 0x0069A090
Math::Vector3f CCObject::GetPosition(const Math::Vector3f& vFrom) const
{
    return Math::Vector3f(m_vPosition.x, m_vPosition.y, m_vPosition.z);
}

// PC 0x0069A0C0
void* CCObject::GetEffectContext() const
{
    return m_pEffectContext;
}

// PC 0x0069A0D0
void* CCObject::GetEffectsList() const
{
    return m_pEffectsList;
}

// PC 0x0069A0E0
bool CCObject::GetAttachmentPosition(int nAttachment, Math::Vector3f& vPosition, int nBone, int nFlags, int nSpace) const
{
    vPosition = m_vPosition;
    return true;
}

// PC 0x0069A100
Graphics::IModel* CCObject::GetModelForEffects() const
{
    return GetModel();
}

// PC 0x0069A110
void CCObject::SetHovered(bool bHovered)
{
    m_bHovered = bHovered;
    UpdateHighlight();
}

// PC 0x0069A130
void CCObject::ProcessScriptEvent(CScriptEvent* pEvent)
{
    ProcessScriptEvent(&pEvent);
}

// PC 0x0069A140
CCObject::~CCObject()
{
    CCVisualEffectsManager::GetInstance()->RemoveObjectEffects(m_idSelf.Get(), 1);
    AnimBase::ReleaseObject(this);
    if (g_pAppManager && g_pAppManager->m_pServerAIMaster)
    {
        m_lstCommands.Clear();
        if (m_pLastCommand)
        {
            g_pAppManager->m_pServerAIMaster->m_pCommandHandler->m_Commands.Free(m_pLastCommand);
        }
    }
    if (m_pSubActionQueue && g_pAppManager && g_pAppManager->m_pServerAIMaster)
    {
        m_pSubActionQueue->ClearSubActions();
        delete m_pSubActionQueue;
        m_pSubActionQueue = NULL;
    }
    if (m_pCurrentEvent)
    {
        delete m_pCurrentEvent;
        m_pCurrentEvent = 0;
    }
    if (m_pCurrentItemEvent)
    {
        delete m_pCurrentItemEvent;
        m_pCurrentItemEvent = 0;
    }
    if (m_pAnimBase)
    {
        delete m_pAnimBase;
        m_pAnimBase = 0;
    }
    SEffectsHolder::ClearEffects();
    if (m_pEffectsList)
    {
        delete (CEffectsList*)m_pEffectsList;
        m_pEffectsList = 0;
    }
    if (m_pProjectileQueue)
    {
        delete m_pProjectileQueue;
        m_pProjectileQueue = 0;
    }
    if (m_nAttachParent != (unsigned int)-1)
    {
        CCObject* pParent = (CCObject*)GetObjectById(m_nAttachParent);
        if (pParent)
        {
            unsigned int nId = m_idSelf.Get();
            if (pParent->m_aAttachedObjects.GetSize() != 0)
            {
                pParent->m_aAttachedObjects.Remove(nId);
            }
        }
    }
    for (unsigned int i = 0; i < m_aAttachedObjects.GetSize(); ++i)
    {
        CCObject* pChild = (CCObject*)GetObjectById(m_aAttachedObjects[i]);
        if (pChild)
        {
            pChild->m_nAttachParent = (unsigned int)-1;
        }
    }
    if (g_pAppManager && g_pAppManager->m_pServerAIMaster)
    {
        if (m_bRegisteredWithAI)
        {
            g_pAppManager->m_pAIMaster->RemoveObject(this);
            m_bRegisteredWithAI = false;
        }
        m_nAreaId = (unsigned int)-1;
        GameObjectArray::RemoveObject(m_idSelf.Get());
    }
    while (m_aFireAndForgetOverlays.GetSize() != 0)
    {
        delete m_aFireAndForgetOverlays[m_aFireAndForgetOverlays.GetSize() - 1];
        m_aFireAndForgetOverlays.RemoveAt(m_aFireAndForgetOverlays.GetSize() - 1);
    }
    if (m_pEffectContext)
    {
        delete (CEffectContext*)m_pEffectContext;
        m_pEffectContext = 0;
    }
    GameObjectArray::DeleteObject(m_idSelf.Get(), true);
    ClearGraphicsObject(0);
    if (m_pGraphicsObject)
    {
        GetGraphics()->GetScene()->RemoveObject(m_pGraphicsObject, 0);
        delete (Graphics::IModel*)m_pGraphicsObject;
        m_pGraphicsObject = 0;
    }
}

// PC 0x0069A600
void CCObject::ReplayAnimationEvents(bool bSkip)
{
    static ECBase::ECDynArray<AnimationEvent*> s_aEvents;
    AnimationEventQueue* pQueue = AnimationEventQueue::GetInstance();
    pQueue->GetEvents(m_idSelf.GetValue(), s_aEvents, true);
    for (unsigned int i = 0; i < s_aEvents.GetSize(); ++i)
    {
        HandleAnimationEvent(s_aEvents[i], bSkip);
    }
    s_aEvents.DeleteAll(false);
}

// PC 0x0069A6E0
void CCObject::QueueLoopingOverlay(int nAnimation, int nDuration, float fSpeed, int nFlags)
{
    IsLoopingAnimation(nAnimation);
    OverlayAnimation* pOverlay = new OverlayAnimation();
    pOverlay->m_nAnimation = nAnimation;
    pOverlay->m_nDuration = nDuration;
    pOverlay->m_fSpeed = fSpeed;
    pOverlay->m_nFlags = nFlags;
    pOverlay->m_nState = 0;
    m_aLoopingOverlays.Add(pOverlay);
}

// PC 0x0069A740
void CCObject::QueueFireAndForgetOverlay(int nAnimation, int nDuration, float fSpeed, int nFlags)
{
    IsLoopingAnimation(nAnimation);
    OverlayAnimation* pOverlay = new OverlayAnimation();
    pOverlay->m_nAnimation = nAnimation;
    pOverlay->m_nDuration = nDuration;
    pOverlay->m_fSpeed = fSpeed;
    pOverlay->m_nFlags = nFlags;
    pOverlay->m_nState = 0;
    m_aFireAndForgetOverlays.Add(pOverlay);
}

// PC 0x0069A7A0
void CCObject::UpdateModelVisibility()
{
    bool bSelectable = IsSelectable();
    ECBase::ECDynArray<Graphics::IModel*> aModels;
    GetModels(aModels);
    ECBase::ECDynArray<CCObject*> aEffects;
    unsigned int nId = m_idSelf.GetValue();
    CCVisualEffectsManager::GetInstance()->GetObjectEffects(nId, &aEffects);
    for (unsigned int i = 0; i < aEffects.GetSize(); ++i)
    {
        CCObject* pEffect = aEffects[i];
        if (pEffect)
        {
            AnimBase* pAnimBase = pEffect->GetAnimBase();
            if (pAnimBase)
            {
                Graphics::IModel* pModel = pAnimBase->m_pModelHolder->m_pModel;
                aModels.Add(pModel);
            }
        }
    }
    for (unsigned int i = 0; i < aModels.GetSize(); ++i)
    {
        if (aModels[i])
        {
            if (bSelectable)
            {
                aModels[i]->SetFlags(1);
            }
            else
            {
                aModels[i]->ClearFlags(1);
            }
        }
    }
}

// PC 0x0069A920
void CCObject::GetModels(ECBase::ECDynArray<Graphics::IModel*>& aModels) const
{
    if (GetModel())
    {
        Graphics::IModel* pModel = GetModel();
        aModels.Add(pModel);
    }
}

// PC 0x0069A950
void CCObject::SetInteractive(bool bInteractive)
{
    if (m_bInteractive == bInteractive)
    {
        return;
    }
    int nGameMode = g_pAppManager->GetGameMode();
    bool bImmediate = nGameMode == 0 || nGameMode == 1;
    m_bInteractive = bInteractive;
    int nFadeState;
    if (bInteractive)
    {
        if (!m_bRegisteredWithAI)
        {
            g_pAppManager->m_pAIMaster->AddObject(this);
            m_bRegisteredWithAI = true;
        }
        CCArea* pArea = g_pAppManager->GetAreaById(m_nAreaId);
        if (pArea)
        {
            SetAreaLighting(pArea->m_pAreaLighting);
            if (!g_pAppManager->IsCreatureInParty(m_idSelf.GetValue()))
            {
                ApplyAllEffects(false);
            }
            nFadeState = FADE_STATE_VISIBLE;
            if (bImmediate)
            {
                SetFadeState(nFadeState);
            }
            else
            {
                SetFadeStateImmediate(FADE_STATE_VISIBLE);
            }
        }
    }
    else
    {
        nFadeState = FADE_STATE_HIDDEN;
        if (bImmediate)
        {
            SetFadeState(nFadeState);
        }
        else
        {
            SetFadeStateImmediate(FADE_STATE_HIDDEN);
            if (m_bRegisteredWithAI)
            {
                g_pAppManager->m_pAIMaster->RemoveObject(this);
                m_bRegisteredWithAI = false;
            }
            RefreshInWorld();
        }
    }
    UpdateFade();
    UpdatePlotIcon();
    int nOption = OPTION_HIGHLIGHT_INTERACTIVE;
    bool bHighlight = COptions::GetInstance()->GetBool(nOption);
    nOption = OPTION_HIGHLIGHT_INTERACTIVE;
    bool bSelection = COptions::GetInstance()->GetBool(nOption);
    OnSelectionChanged(bHighlight, bSelection);
    UpdateModelVisibility();
}

// PC 0x0069AAD0
bool CCObject::ReadDataFromGFF(CResGFF* pGFF, CResStruct* pStruct, int nFlags)
{
    BOOL bSuccess;
    Math::Vector3f vPosition(0.0f, 0.0f, 0.0f);
    vPosition.x = pGFF->ReadFieldFLOAT(pStruct, "XPosition", bSuccess, m_vPosition.x);
    BOOL bResult = bSuccess & 1;
    vPosition.y = pGFF->ReadFieldFLOAT(pStruct, "YPosition", bSuccess, m_vPosition.y);
    bResult &= bSuccess;
    vPosition.z = pGFF->ReadFieldFLOAT(pStruct, "ZPosition", bSuccess, m_vPosition.z);
    bResult &= bSuccess;
    SetPos(vPosition, false);
    m_qOrientation.x = pGFF->ReadFieldFLOAT(pStruct, "XOrientation", bSuccess, 0.0f);
    bResult &= bSuccess;
    m_qOrientation.y = pGFF->ReadFieldFLOAT(pStruct, "YOrientation", bSuccess, 0.0f);
    bResult &= bSuccess;
    m_qOrientation.z = pGFF->ReadFieldFLOAT(pStruct, "ZOrientation", bSuccess, 0.0f);
    bResult &= bSuccess;
    m_qOrientation.w = pGFF->ReadFieldFLOAT(pStruct, "WOrientation", bSuccess, 1.0f);
    bResult &= bSuccess;
    SetOrientation(m_qOrientation.GetDirection());
    SetName(pGFF->ReadFieldTlkString(pStruct, "LocName", bSuccess, m_attrName.Get()));
    bResult &= bSuccess;
    ECBase::ECString sTag = pGFF->ReadFieldECString(pStruct, "Tag", bSuccess, m_sTag);
    if (!sTag.IsEmpty())
    {
        m_sTag = sTag;
    }
    int nActive = pGFF->ReadFieldINT(pStruct, "Active", bSuccess, 0);
    if (bSuccess)
    {
        m_bActive = nActive != 0;
    }
    CResRef resTemplate = pGFF->ReadFieldCResRef(pStruct, "TemplateResRef", bSuccess, CResRef(""));
    if (bSuccess)
    {
        resTemplate.GetString(m_sTemplateResRef);
    }
    CResRef resScript = pGFF->ReadFieldCResRef(pStruct, "EventScript", bSuccess, CResRef(""));
    if (bSuccess && resScript.IsValid())
    {
        ECBase::ECString sScript;
        resScript.GetString(sScript);
        m_sScript = sScript;
        m_bScriptSet = false;
    }
    m_bDestroyOnRemove = pGFF->ReadFieldBYTE(pStruct, "IsDestroyable", bSuccess, m_bDestroyOnRemove) != 0;
    m_bPlot = pGFF->ReadFieldBYTE(pStruct, "Plot", bSuccess, m_bPlot) != 0;
    m_bImmortal = pGFF->ReadFieldBYTE(pStruct, "Immortal", bSuccess, (unsigned char)m_bImmortal);
    CResStruct scripts;
    pGFF->GetStructFromStruct(&scripts, pStruct, "EventScripts");
    CResList list;
    pGFF->GetList(&list, &scripts, "EnabledEvents");
    for (int i = 0; i < pGFF->GetListCount(&list); ++i)
    {
        CResStruct element;
        pGFF->GetListElement(&element, &list, i);
        int nEventId = pGFF->ReadFieldINT(&element, "EventId", bSuccess, 0);
        m_setEnabledEvents.insert(m_setEnabledEvents.end(), nEventId);
    }
    pGFF->GetList(&list, &scripts, "EventListeners");
    for (int i = 0; i < pGFF->GetListCount(&list); ++i)
    {
        CResStruct element;
        pGFF->GetListElement(&element, &list, i);
        ScriptEventListener* pListener = new ScriptEventListener();
        pListener->ReadFromGFF(pGFF, &element);
        m_aEventListeners.Add(pListener);
    }
    m_nLastHostileActor = pGFF->ReadFieldDWORD(pStruct, "LastHostileActor", bSuccess, m_nLastHostileActor);
    m_bGroupOverridden = pGFF->ReadFieldBYTE(pStruct, "GroupOverridden", bSuccess, (unsigned char)m_bGroupOverridden);
    m_bGroupForceHostile = pGFF->ReadFieldBYTE(pStruct, "GroupForceHsti", bSuccess, (unsigned char)m_bGroupForceHostile);
    m_nGroupId = pGFF->ReadFieldDWORD(pStruct, "GroupId", bSuccess, m_nGroupId);
    m_nTeamId = pGFF->ReadFieldINT(pStruct, "TeamId", bSuccess, m_nTeamId);
    m_nOriginalTeamId = m_nTeamId;
    int nAILevel = pGFF->ReadFieldINT(pStruct, "AILevel", bSuccess, m_nAILevel);
    if (bSuccess)
    {
        SetAILevel(nAILevel);
        m_bAILevelOverridden = TRUE;
    }
    m_fInteractRadius = pGFF->ReadFieldFLOAT(pStruct, "InteractRadius", bSuccess, m_fInteractRadius);
    int aEffectData[3] = { 0, 0, 0 };
    SEffectsHolder::ReadEffects(pGFF, pStruct, aEffectData);
    CVariableTable::ReadVariables(pGFF, pStruct, (nFlags & 1) != 1);
    m_resConversation = pGFF->ReadFieldCResRef(pStruct, "Conversation", bSuccess, m_resConversation);
    return bResult != 0;
}

// PC 0x0069B270
void CCObject::AddEventListener(unsigned int nListener, int nEventType)
{
    ScriptEventListener* pListener = FindEventListener(nEventType);
    unsigned int i = 0;
    if (pListener == 0)
    {
        pListener = new ScriptEventListener();
        pListener->m_nEventType = nEventType;
        for (; i < m_aEventListeners.GetSize(); ++i)
        {
            ScriptEventListener* pOther = m_aEventListeners[i];
            if (pOther && nEventType < pOther->m_nEventType)
            {
                m_aEventListeners.InsertAt(pListener, i);
                break;
            }
        }
        if (i == m_aEventListeners.GetSize())
        {
            m_aEventListeners.Add(pListener);
        }
    }
    pListener->m_aListeners.Add(nListener);
}

// PC 0x0069B3D0
void CCObject::PlayAnimation(int nAnimation, float fSpeed, float fBlendTime, bool bRestart)
{
    if (fBlendTime <= -2.0f)
    {
        int nLength = GetAnimationSequenceLength(nAnimation);
        fBlendTime = 1000.0 / (double)GetBlendTime(nLength, fBlendTime);
    }
    if (AnimationTable::GetLooping(nAnimation, false) == 1)
    {
        if (IsLoopingAnimation(nAnimation) == true)
        {
            QueueLoopingOverlay(nAnimation, -1, fSpeed, 0);
        }
        else
        {
            QueueFireAndForgetOverlay(nAnimation, 0, fSpeed, 0);
        }
        return;
    }
    if (IsAnimationLooping(nAnimation))
    {
        if (m_pAnimBase == 0)
        {
            ClearPositionUpdate();
            return;
        }
        if (nAnimation == 1)
        {
            fSpeed = (double)(rand() % 90) / 100.0 - 0.45f + fSpeed;
        }
        StartAnimation(nAnimation, fSpeed, fBlendTime, 0.0f, ECBase::ECString(L"Default"), ECBase::ECString(L"Default"), true);
        m_nInteractionType = 0;
        ClearPositionUpdate();
        return;
    }
    if (AsCreature())
    {
        int nNext = AnimationTable::GetNextAnimation((unsigned short)nAnimation);
        if (IsAnimationLooping(nNext))
        {
            StartAnimation(nNext, fSpeed, fBlendTime, 0.0f, ECBase::ECString(L"Default"), ECBase::ECString(L"Default"), true);
            m_nInteractionType = 0;
            ClearPositionUpdate();
        }
    }
}

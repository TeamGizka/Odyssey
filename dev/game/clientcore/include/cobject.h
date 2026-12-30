#ifndef COBJECT_H
#define COBJECT_H

#include "cgameobject.h"
#include "animbase.h"
#include "../SmartData/SmartObject.h"
#include "../Shared/BaseClasses/ECDynArray.h"
#include "../Shared/BaseClasses/ECLinkedList.h"
#include "../Shared/BaseClasses/ECString.h"
#include "../Shared/TlkString.h"
#include "../Input/include/TypeStringMap.h"
#include "../Shared/Math/Vector.h"
#include "SEffectsHolder.h"
#include "sscriptevent.h"
#include "svartable.h"
#include "GFFReader.h"
#include <set>

class AnimationEvent;

enum
{
    OPTION_HIGHLIGHT_INTERACTIVE = 45
};

class COptions
{
public:
    static COptions* GetInstance();
    bool GetBool(int& nOption);
};

class AnimationEventQueue
{
public:
    static AnimationEventQueue* GetInstance();
    void GetEvents(unsigned int nObject, ECBase::ECDynArray<AnimationEvent*>& aEvents, bool bClear);
};


class CEffectsList
{
public:
    CEffectsList();
    ~CEffectsList();

    CGameEffect* GetCurrentEffect();

    unsigned char m_aEffectData[20];
};

class CEffectContext
{
public:
    CEffectContext();
    ~CEffectContext();

    unsigned char m_aContextData[12];
};

class AnimationEvent;
class CCArea;
class CCRoom;
class CCCreature;
class CCModule;
class CCEffectVisual;
struct ScriptEventData
{
    unsigned char m_aEventHeader[72];
    int           m_nEventType;
};

enum
{
    FADE_STATE_HIDDEN = 0,
    FADE_STATE_VISIBLE = 1,
    FADE_STATE_FADING_IN = 2,
    FADE_STATE_FADING_OUT = 3
};

enum
{
    FADE_MODE_LOCKED = 1
};

enum
{
    APPEARANCE_CLASS_NO_EFFECTS = 38
};

enum
{
    ANIMATION_TYPE_ATTACK = 31,
    ANIMATION_TYPE_RECOVERY = 32
};

class CScriptEvent;
class CGameEffect;
class CSAISubAction;
class CSAISubActionQueue;
class ECLinkedList;
class MutableGFFStructInstance;
class GFFStructDefinitionReader;

namespace Graphics
{
class IModel;
}

struct OverlayAnimation
{
    int   m_nAnimation;
    int   m_nDuration;
    float m_fSpeed;
    int   m_nFlags;
    int   m_nState;
    int   m_nTimeRemaining;
};

struct ScriptEventListener
{
    ScriptEventListener();
    void ReadFromGFF(CResGFF* pGFF, CResStruct* pStruct);

    int                     m_nEventType;
    ECBase::ECDynArray<unsigned int> m_aListeners;
};

class CCObject;
float GetDistanceToCamera(const CCObject* a_pObject);

class CCObject : public CGameObject, public SmartData::SmartObject, public SEffectsHolder
{
public:
    CCObject(unsigned char nObjectType, unsigned int nId);
    virtual ~CCObject();

    virtual void SetId(unsigned int nId);
    virtual CCObject* AsObject() { return this; }
    virtual SEffectsHolder* AsEffectsHolder() { return this; }
    virtual void SaveDataToGFF(MutableGFFStructInstance& gff);
    virtual bool ReadDataFromGFF(CResGFF* pGFF, CResStruct* pStruct, int nFlags);
    virtual bool ReadDataFromGFF(MutableGFFStructInstance& gff, int nVersion);
    virtual void GetDebugString(ECBase::ECString& sDebug);

    virtual Math::Vector3f GetPosition(int nSpace) const;
    virtual void SetFacing(float fFacing);
    virtual void OnPositionChanged(const Math::Vector3f& vOldPosition, bool bTeleport);
    virtual void OnOrientationChanged();
    virtual bool CanBeAddedToArea(CCArea* pArea, int nReason) { return true; }
    virtual bool LoadDataFromGFF(MutableGFFStructInstance& gff);
    virtual void DestroyVisualEffects();
    void ClearObjectEffects(int nType, int nReason);
    virtual void OnRemovedFromWorld(int nReason) {}
    virtual bool IsLootable() const { return false; }
    virtual bool GetAttachmentPosition(int nAttachment, Math::Vector3f& vPosition, int nBone, int nFlags, int nSpace) const;
    virtual float GetPersonalSpace() const { return 0.0f; }
    virtual CCArea* GetArea() const;
    virtual void UpdateAreaPosition(int nReason);
    virtual bool IsAreaLoaded() const;
    virtual void OnRoomChanged();
    virtual void PlayAnimation(int nAnimation, float fSpeed, float fBlendTime, bool bRestart);
    virtual int GetCurrentAnimation() const;
    virtual bool HandleAnimationEvent(AnimationEvent* pEvent, bool bSkip);
    virtual void OnAnimationStarted(int nAnimation) {}
    virtual void OnAnimationLooped() {}
    virtual CGameObject* GetObjectById(unsigned int nId) const;
    virtual void HandleEvent(int nEvent, void* pSource, void* pData, int nParam1, int nParam2);
    virtual bool HandleAnimDoneEvent(AnimationEvent* pEvent);
    virtual bool HandleAnimStartEvent(AnimationEvent* pEvent);
    virtual bool HandleBlendStartEvent(AnimationEvent* pEvent);
    virtual void HandleSoundEvent(AnimationEvent* pEvent, int nSound) {}
    virtual bool HandleProjectileFireEvent(AnimationEvent* pEvent);
    virtual bool HandleEmitterDetonateEvent(AnimationEvent* pEvent);
    virtual bool HandleGameSpeedEvent(AnimationEvent* pEvent);
    virtual bool HandleVFXInstantEvent(AnimationEvent* pEvent);
    virtual void OnCommandStarted(int nCommandType) {}
    virtual void HandleImpactEvent() {}
    virtual void OnProjectileFired() {}
    virtual void AddToArea(CCArea* pArea, const Math::Vector3f& vPosition, int nReason);
    virtual void RemoveFromArea();
    virtual unsigned short GetSoundSetEntry(int nEntry) const;
    virtual void SetAreaLighting(void* pLighting);
    virtual void RefreshInWorld();
    virtual Graphics::IModel* GetModelForEffects() const;
    virtual void AnimationUpdate(float fDeltaTime);
    virtual void ClearPositionUpdate();
    virtual void AnimatePositionAndOrientation(float fDeltaTime);
    virtual void OnAnimatedMove(float fDeltaTime, const Math::Vector3f& vPosition, void* pMotion) {}
    virtual int GetCurrentHealth() const { return -1; }
    virtual void SetCurrentHealth(int nHealth, bool bNotify) {}
    virtual int GetMaxHealth() const { return -1; }
    virtual void ForceCurrentHealth(int nHealth) {}
    virtual void SetName(const TlkString& lsName);
    virtual void SetSelectable(bool bSelectable);
    virtual bool IsSelectable() const;
    virtual void SetInteractive(bool bInteractive);
    virtual void SetActive(bool bActive);
    virtual bool SetLevelOfDetail(int nLevelOfDetail);
    virtual void SetWeaponState(int nWeaponState);
    virtual int GetLevelOfDetail() const;
    virtual void SetScriptLock(int nLock);
    virtual void UpdateVisibility() {}
    virtual void ApplyAppearance() = 0;
    virtual void LoadAppearance() = 0;
    virtual void OnAppearanceLoaded(int nAppearance) {}
    virtual void SetPlot(bool bPlot);
    virtual BOOL IsImmortal() const { return m_bImmortal; }
    virtual void SetImmortal(BOOL bImmortal);
    virtual void SetGroupId(int nGroupId);
    virtual bool IsHostile() const { return false; }
    virtual void ClearAnimatePosition();
    virtual void FireDamagedEvent(bool bCritical, int nDamage, int nSource, int nEffect, bool bImmediate);
    virtual bool CanTalk(int nSpeaker) const { return false; }
    virtual void SetPlotDestination(bool a_bPlotDestination) {}
    virtual void SetPlotGiver(bool a_bPlotGiver) {}
    virtual void UpdatePlotIcon();
    virtual bool IsTargetableFlagSet() const;
    virtual bool IsInteractableFlagSet() const;
    virtual void DestroyObject(int nDelay);
    virtual bool IsTargetable() const;
    void SetTargetable(bool a_bTargetable);
    virtual bool IsCloseToCamera() const;
    virtual bool IsValid() const { return true; }
    virtual void OnSelectionChanged(int nSelection, int nReason) {}
    virtual void SetHighlightable(bool bHighlightable);
    virtual float GetHeightOffset(int nSpace) const;
    virtual void SetHovered(bool bHovered);
    virtual void SetHighlightState(int nState) {}
    virtual void GetModels(ECBase::ECDynArray<Graphics::IModel*>& aModels) const;

    virtual void* GetEffectsList() const;
    virtual void* GetEffectsList();
    virtual void OnEffectApplied(CGameEffect* pEffect);
    virtual unsigned int GetOwnerId() const;
    virtual SmartData::IAttribute* GetAttributes();
    virtual void ProcessScriptEvent(CScriptEvent* pEvent);
    virtual void* GetEffectContext() const;
    virtual void PlayEffectAnimation(int nAnimation);
    virtual int ApplyVisualEffect(CGameEffect* pEffect);
    virtual int HandleNewVisualEffect(void* pVisualEffect, int nEffectId, int nTarget, const Math::Vector3f* pSource, const Math::Vector3f* pTarget);
    virtual void RemoveVisualEffect(int nEffectId, int nTarget);
    virtual void RemoveVisualEffects(CGameEffect* pEffect);
    virtual void SetEffectsVisible(bool bVisible);
    virtual void SetAnimationSpeedScale(float fScale);
    virtual AnimBase* GetAnimBase() const;
    virtual int GetAnimationLevelOfDetail() const;
    virtual bool CanReceiveEffects() const;
    virtual bool IsActive() const;

    void SetOrientation(const Math::Vector3f& vOrientation);
    CCArea* GetCurrentArea() const;
    int GetAppearanceClass() const;
    bool HasAnimationTree() const;
    bool IsEventOfType(ScriptEventData* pData, int nType);
    void ApplyEffectsVisual(CGameEffect* pEffect);
    void UpdateAttachedObjects();
    int GetNextLoopingAnimation(int nCurrent, int nAnimation);
    bool CanShowVisualEffects() const;
    CGameEffect* GetCurrentVisualEffect();
    bool StartConversation(unsigned int nTarget, const ECBase::ECString& sConversation);
    void GetDefaultConversation(ECBase::ECString& sConversation);
    void SetVisibleAttribute(bool bVisible);
    void ApplyEffectToObject(int nDuration, CCEffectVisual* pEffect, int nParam1, int nParam2, int nParam3, int nParam4, int nParam5);
    bool CreateAnimBase(int nAnimBaseType);
    bool HasAnimation(int nAnimation) const;
    int GetAnimationLength(int nAnimation) const;
    bool IsAnimationLooping(int nAnimation) const;
    bool HasSkeleton() const;
    int GetBlendTime(int nDuration, float fBlendFlag);
    void SetFade(float fAlpha, bool bPaused);
    bool ApplyFade(bool bForce);
    float GetFadeAlpha() const;
    void ResetFade();
    void SetAnimationRoom();
    void QueueWeaponState(int nWeaponState);
    int GetWeaponState() const;
    void PushPreConversationLevelOfDetail();
    void PopPreConversationLevelOfDetail();
    BOOL IsDead() const;
    CSAICommand* GetCurrentCommand();
    int GetCurrentCommandType() const;
    bool HasCommand(int nCommandType);
    CSAICommand* GetCommandByIndex(unsigned short nIndex);
    void ClearCurrentCommand(int nResult, BOOL bImmediate, bool bWithCore, bool bIncludeStatic);
    int GetCurrentSubActionType();
    void StartNextCommand();
    void ClearAllCommands(bool bWithCore, bool bIncludeStatic);
    void RemoveCommand(unsigned short nId);
    void RemoveCommandByIndex(unsigned short nIndex);
    void SetLastCommand(CSAICommand* pCommand);
    int RunSubActions(unsigned long nCalendarDay, unsigned long nTimeOfDay, unsigned int nElapsedTime);
    BOOL AddCommand(CSAICommand* pCommand, BOOL bAddToFront, int nAddBehavior);
    void InsertSubAction(CSAISubAction* pSubAction, BOOL bAddToFront);
    BOOL AddCommand(unsigned char nCommandId, CDataArrays* pParameters, BOOL bAddToFront, BOOL bStatic, BOOL bPlayerIssued, int nAddBehavior, bool bCommandComplete);
    BOOL AddCommand(unsigned char nCommandId, CDataArrays* pParameters, BOOL bAddToFront);
    BOOL AddJumpToLocationCommand(const Math::Vector3f& vPosition, unsigned int oidArea, BOOL bInstant, BOOL bAddToFront, BOOL bStatic);
    void AIUpdate(unsigned long nCalendarDay, unsigned long nTimeOfDay);
    void AddSubAction(int nSubActionId, CDataArrays* pParameters, BOOL bAddToFront, bool bCore, int nDuration);
    static float GetCombinedPersonalSpace(CCObject* pFirst, CCObject* pSecond);
    bool IsLoopingAnimation(int nAnimation) const;
    void UpdateGroundData();
    void SetPos(const Math::Vector3f& vPosition, bool bForce);
    void SetAnimationPosition();
    int GetIdleAnimation() const;
    void SetLoopingAnimation(int nAnimation);
    int GetLoopingAnimation() const;
    void SetTargetPosition(const Math::Vector3f& vPosition);
    void SetTargetFacing(float fFacing);
    void SetMotionType(int nMotionType);
    int GetAnimationSequenceLength(int nAnimation);
    Graphics::IModel* GetModel() const;
    void StartAnimation(int nAnimation, float fSpeed, float fBlendIn, float fWeight, ECBase::ECString sBlendTree, ECBase::ECString sOverlay, bool bAttach);
    void QueueLoopingOverlay(int nAnimation, int nDuration, float fSpeed, int nFlags);
    void QueueFireAndForgetOverlay(int nAnimation, int nDuration, float fSpeed, int nFlags);
    void UpdateModelVisibility();
    void SetAIUpdate(bool bUpdate);
    void ReplayAnimationEvents(bool bSkip);
    void AddEventListener(unsigned int nListener, int nEventType);
    void SetAILevel(int nAILevel);
    void SetName(const ECBase::ECString& sName);
    void ProcessScriptEvent(CScriptEvent** ppEvent);
    float GetTargetFadeAlpha();
    void UpdateFade();
    void SetFadeState(unsigned char nFadeState);
    void SetFadeStateImmediate(unsigned char nFadeState);
    void SetCurrentRoom(CCRoom* pRoom);
    void UpdateCurrentRoom();
    void SetObjectVisible(bool bVisible);
    void SnapToWalkmesh(int nSearchType, int nFlags);
    void PlayIdleAnimation(bool bForce);
    void SetTag(const ECBase::ECString& sTag);
    void UpdateHighlight();
    void ResetAnimationBlends();
    void QueueOverlayAnimation(int nAnimation, bool bForce, float fSpeed);
    unsigned int GetNearestObjectByTag(const ECBase::ECString& sTag, bool bInactive, float fRange, bool* pFound);
    int RunEventScript(CScriptEvent* pEvent, ECBase::ECString* psScript);
    ScriptEventListener* FindEventListener(int nEventType);
    void ApplyVisualEffectsOnActivate();
    void ClearLookAt();
    void UpdateParty();
    CCObject* GetProjectileSource();
    void ProcessEventWithScript(CScriptEvent** ppEvent, const ECBase::ECString& sScript);
    void SetAlwaysUpdate(bool bAlwaysUpdate);
    void ClearGraphicsObject(int nReason);
    ECBase::ECLinkedList<unsigned int>* GetProjectileQueue();
    void RemoveEventListener(int nListener, int nEventType);
    void AddAttachedObject(unsigned int nId);
    void RemoveAttachedObject(unsigned int nId);
    void SetAsCameraTarget();

    static ECBase::ECDynArray<unsigned int> s_aAlwaysUpdateObjects;
    static float s_fAlwaysUpdateTime;

public:
    SmartData::Attribute<ECBase::ECString, SmartData::NoMemberLookup, SmartData::ExternalStorage, SmartData::ObserverNotification> m_attrTag;
    SmartData::Attribute<float, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> m_attrPositionX;
    SmartData::Attribute<float, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> m_attrPositionY;
    SmartData::Attribute<float, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> m_attrFacing;
    ECBase::ECString m_sTag;
    SmartData::Attribute<TlkString, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> m_attrName;
    ECBase::ECDynArray<unsigned int> m_aAttachedObjects;
    unsigned int     m_nAttachParent;
    Math::Vector3f   m_vPosition;
    Math::Vector3f   m_vOrientation;
    Math::Quaternionf m_qOrientation;
    int              m_nCurrentRoomId;
    AnimBase*        m_pAnimBase;
    CEffectsList*    m_pEffectsList;
    ECBase::ECLinkedList<unsigned int>* m_pProjectileQueue;
    void*            m_pAttachParent;
    void*            m_pWorldObject;
    ECBase::ECDynArray<OverlayAnimation*> m_aFireAndForgetOverlays;
    ECBase::ECDynArray<OverlayAnimation*> m_aLoopingOverlays;
    int              m_nOverlayCount;
    unsigned char    m_nFadeState;
    unsigned char    m_nTargetFadeState;
    float            m_fFadeAlpha;
    float            m_fAppliedFadeAlpha;
    float            m_fAnimationSpeedScale;
    float            m_fAppliedAnimationSpeedScale;
    float            m_fFadeTime;
    bool             m_bAnimationsPaused;
    bool             m_bAppliedAnimationsPaused;
    int              m_nFadeFlags;
    bool             m_bInteractive;
    Math::Vector3f   m_vGroundNormal;
    float            m_fGroundZ;
    bool             m_bGroundDataValid;
    int              m_nFadeMode;
    ECBase::ECString m_sTemplateResRef;
    ECBase::ECString m_sDisplayName;
    ECBase::ECString m_sDescription;
    ECBase::ECString m_sLocalizedName;
    bool             m_bSelectable;
    bool             m_bSelectionLocked;
    bool             m_bAlwaysUpdate;
    int              m_nSelectionMode;
    float            m_fSelectionScale;
    int              m_nSelectionFlags;
    float            m_fSelectionRadius;
    bool             m_bPositionUpdatePending;
    unsigned int     m_nAreaId;
    bool             m_bAnimBaseCreated;
    bool             m_bPlotDestination;
    bool             m_bPlotGiver;
    SmartData::Attribute<bool, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> m_attrVisible;
    ECBase::ECString m_sScript;
    bool             m_bScriptSet;
    std::set<int>    m_setEnabledEvents;
    ECBase::ECDynArray<ScriptEventListener*> m_aEventListeners;
    CScriptEvent*    m_pCurrentEvent;
    CScriptEvent*    m_pCurrentItemEvent;
    int              m_nAILevel;
    BOOL             m_bAILevelOverridden;
    void*            m_pEffectContext;
    bool             m_bDestroyOnRemove;
    bool             m_bDestroyQueued;
    BOOL             m_bImmortal;
    bool             m_bPlot;
    bool             m_bActive;
    bool             m_bForceVisible;
    CSAICommand*     m_pLastCommand;
    ECBase::ECLinkedList<CSAICommand*> m_lstCommands;
    CSAISubActionQueue* m_pSubActionQueue;
    CScriptVarTable  m_ScriptVars;
    unsigned int     m_nLastHostileActor;
    BOOL             m_bGroupOverridden;
    BOOL             m_bGroupForceHostile;
    int              m_nGroupId;
    int              m_nTeamId;
    int              m_nOriginalTeamId;
    float            m_fInteractRadius;
    int              m_nInteractionType;
    unsigned int     m_nCommandResult;
    CResRef          m_resConversation;
    CCRoom*          m_pCurrentRoom;
    bool             m_bAnimatePosition;
    bool             m_bDeactivatePending;
    int              m_nPreConversationWeaponState;
    int              m_nPreConversationLevelOfDetail;
    bool             m_bTargetable;
    bool             m_bHighlightable;
    bool             m_bHighlighted;
    bool             m_bHovered;
    bool             m_bForceHighlight;
    bool             m_bRegisteredWithAI;
    void*            m_pGraphicsObject;
};

extern bool g_bHighlightAll;

enum CObjectType
{
    C_OBJECT_TYPE_MODULE = 3,
    C_OBJECT_TYPE_AREA = 4,
    C_OBJECT_TYPE_STORE = 5,
    C_OBJECT_TYPE_CREATURE = 6,
    C_OBJECT_TYPE_ITEM = 7,
    C_OBJECT_TYPE_TRIGGER = 8,
    C_OBJECT_TYPE_PROJECTILE = 9,
    C_OBJECT_TYPE_PLACEABLE = 10,
    C_OBJECT_TYPE_AREA_OF_EFFECT = 12,
    C_OBJECT_TYPE_WAYPOINT = 13,
    C_OBJECT_TYPE_SOUND = 15,
    C_OBJECT_TYPE_MAPLOCATION = 17,
    C_OBJECT_TYPE_MAPOBJECT = 19
};

#endif // COBJECT_H

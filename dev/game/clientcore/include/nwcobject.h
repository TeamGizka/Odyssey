#ifndef __NWCOBJECT_H__
#define __NWCOBJECT_H__

#include "swgui.h"
#include "gameobjectarray.h"
class CExoLinkedListInternal;
class CResRef;
class CSWCArea;
class CSWCVisualEffectOnObject;
class Vector;
#include "exobase.h"
#include "exoresman.h"
#include "math3d.h"
#include "nwportrait.h"
#include "nwcanimbase.h"

class CSWCAnimBase;
class CAurScene;
class CAurObject;
class CallBack;
class CExoSoundSource;
class CExoStreamingSoundSource;

class CSWCAreaOfEffectObject;
class CSWCCreature;
class CSWCDoor;
class CSWCItem;
class CSWCModule;
class CSWCPlaceable;
class CSWCProjectile;
class CSWCSoundObject;
class CSWCTrigger;
class CSWSAreaOfEffectObject;
class CSWSArea;
class CSWSCreature;
class CSWSDoor;
class CSWSEncounter;
class CSWSItem;
class CSWSModule;
class CSWSObject;
class CSWSPlaceable;
class CSWSSoundObject;
class CSWSStore;
class CSWCStore;
class CSWSTrigger;
class CSWSWaypoint;

void QueuedCallbackFunction(CAurObject* pObject, char* sEvent, void* pUserData);

struct CSWCFireForgetAnimation
{

    enum { ANIMATION_NONE = 10000, DEFAULT_LENGTH = 500, MIN_REMAINING_LENGTH = 50 };

    CSWCFireForgetAnimation();

    BOOL m_bActive;
    unsigned short m_nAnimation;
    unsigned long m_nEndDay;
    unsigned long m_nEndTime;
    unsigned long m_nLength;
    float m_fSpeed;
    void* m_pData;
};

class CSWCObject : public CGameObject
{
public:

    enum { MODEL_SLOT_DEFAULT = 0xff };

    enum TargetActionMenu
    {
        TARGET_ACTION_MENU_PRIMARY = 0,
        TARGET_ACTION_MENU_SKILLS = 1
    };

    enum { HILITE_CHANNEL_HOSTILE = 0 };

    enum { HILITE_CHANNEL_VISUAL_EFFECT = 3 };

    enum { LOAD_MODEL_FLAG_VISUAL_EFFECT = 8 };

    CSWCObject(unsigned char nObjectType);
    virtual ~CSWCObject();
    virtual void SetId(OBJECT_ID nId)  // PC 0x00616FA0  Xbox 0x000475A0
    {
        m_nId = nId;
    }
    // PC 0x00641DB0
    virtual CSWCObject* AsSWCObject()
    {
        return this;
    }
    // PC 0x0063E730  Xbox 0x00098CC0
    virtual CExoString GetName()
    {
        return CExoString("");
    }
    virtual void AIUpdate() = 0;
    virtual BOOL LoadModel(const CResRef& cModel, unsigned char nModel,
                           unsigned char nFlags) = 0;
    virtual void UnloadModel() = 0;
    virtual void UnloadModel(unsigned char nModel) = 0;
    virtual void SetArea(CSWCArea* pArea);
    virtual void SetOrientation(const Vector& vOrientation);
    virtual void SetPosition(const Vector& vPosition);
    // PC 0x004015A0
    virtual void UpdateWalkMesh()
    {
    }

    virtual void AttachToScene(CAurScene* pScene);
    virtual CAurObject* GetModel(unsigned char nSlot, BOOL bFlag);
    virtual BOOL SetAnimation(unsigned short nAnimation, int nFlags, int nParam);
    virtual void AddFireForgetAnimation(unsigned short nAnimation, void* pData);
    virtual BOOL Hilite(const Vector& vColor, unsigned char nModel, float fSpeed,
                        BOOL bPulse);
    virtual BOOL UnHilite(unsigned char nModel);
    virtual BOOL SetEnvMap(int nType, BOOL bRemember, const CResRef& cEnvMap);
    virtual BOOL SetEnvMap(unsigned char nModel, int nType, BOOL bRemember,
                           const CResRef& cEnvMap);
    virtual BOOL AddVisualEffect(unsigned short nEffect, BOOL bImpactOnly,
                                 OBJECT_ID oidCreator,
                                 OBJECT_ID oidTarget,
                                 unsigned char nBeamFlag, unsigned char nFlags,
                                 const Vector& vOffset);
    virtual BOOL DeleteVisualEffect(unsigned short nEffect);
    virtual void KillAllVisualEffects();
    virtual BOOL RefreshVisualEffects(BOOL bFlag);
    virtual void UpdateVisualEffectsList();
    virtual void StopAllVisualEffects();
    virtual BOOL HasVisualEffectApplied(unsigned long nEffect);
    virtual CAurObject* GetCameraFollowPart()  // PC 0x0063E760  Xbox 0x00098CF0
    {
        return m_pAnimBase->GetModel(CSWCObject::MODEL_SLOT_DEFAULT);
    }
    // PC 0x0063E7A0
    virtual int GetFollowingBody()
    {
        return 1;
    }
    // PC 0x00616FE0
    virtual float GetHeadHeightOffset()
    {
        return 1.5f;
    }
    virtual void ActivateHardCodedVisualWithHighestPriority(
        unsigned char nEffectClass, CSWCVisualEffectOnObject* pEffect);
    virtual void DetachVisualEffects();
    virtual void ReAttachVisualEffects();

    virtual void UpdatePopUpBubble();

    virtual void SetPortrait(const CResRef& cPortrait);
    virtual CResRef GetPortrait(unsigned char nSize)  // PC 0x0063E770  Xbox 0x00098D00
    {
        return m_cPortrait.GetPortrait(nSize);
    }
    virtual void SetPortraitId(unsigned short nPortraitId);
    // PC 0x0063E790  Xbox 0x00098D20
    virtual unsigned short GetPortraitId()
    {
        return m_nPortraitId;
    }
    // PC 0x0063E7A0
    virtual BOOL ApplyShadowBlob()
    {
        return TRUE;
    }

    virtual void RemoveShadowBlob();
    // PC 0x00616FB0  Xbox 0x000475B0
    virtual void ShowShadowBlob()
    {
        if (m_pAnimBase != NULL)
        {
            m_pAnimBase->ShowShadowBlob(FALSE);
        }
    }
    // PC 0x00616FD0  Xbox 0x000475D0
    virtual void HideShadowBlob()
    {
        if (m_pAnimBase != NULL)
        {
            m_pAnimBase->HideShadowBlob();
        }
    }

    virtual void SetGroundNormal(const Vector& vNormal);
    // PC 0x0060B310  Xbox 0x0003B100
    virtual void TurnOnShadows()
    {
        if (m_pAnimBase != NULL)
        {
            m_pAnimBase->TurnOnShadows();
        }
    }
    // PC 0x0060B320  Xbox 0x0003B120
    virtual void TurnOffShadows()
    {
        if (m_pAnimBase != NULL)
        {
            m_pAnimBase->TurnOffShadows();
        }
    }
    // PC 0x004015A0
    virtual void SetQuededAnimationCallback()
    {
    }
    // PC 0x0063E7F0
    virtual BOOL ClearQuededAnimationCallback()
    {
        return FALSE;
    }
    // PC 0x0063E7B0  Xbox 0x00098D30
    virtual int BarkString(OBJECT_ID oidObject, const CExoString& sText,
                               const CResRef& cSound, BOOL bForceVisible)
    {
        return BarkBubble(oidObject, sText, cSound, bForceVisible);
    }
    virtual int BarkBubble(OBJECT_ID oidObject, const CExoString& sText,
                           const CResRef& cSound, BOOL bForceVisible);
    // PC 0x0063E7C0
    virtual BOOL LipSync(const CResRef& cLip)
    {
        return FALSE;
    }
    // PC 0x0063E7D0  Xbox 0x00098D40
    virtual void ClientServerSyncHandler_Position(const Vector& vPosition,
                                                      int nFlags, float fTime)
    {
        SetPosition(vPosition);
    }
    virtual void ClientServerSyncHandler_Orientation(const Vector& vOrientation)  // PC 0x0063E7E0  Xbox 0x00098D50
    {
        SetOrientation(vOrientation);
    }
    virtual void ClientServerSyncHandler_Animation(int nAnimation,
                                                   float fSpeed);
    // PC 0x0063E7F0
    virtual BOOL IsHostile()
    {
        return FALSE;
    }

    enum ReticlePointResult
    {
        RETICLE_POINT_UNAVAILABLE = 0,
        RETICLE_POINT_IN_FRONT = 1,
        RETICLE_POINT_BEHIND = 2
    };
    virtual unsigned char GetReticlePoint(Vector& vPoint);
    virtual float GetCanSeeHeight()  // PC 0x00616FE0  Xbox 0x000475F0
    {
        return 1.5f;
    }
#ifndef _XBOX
    virtual float GetStickyMouseThreshhold();
#endif

    float GetAnimationLength(unsigned short nAnimation);
    void InsertFireForgetAnimation(unsigned short nAnimation,
                                  unsigned long nLength, float fSpeed,
                                  void* pData, unsigned long nDelay);
    BOOL GetTopFireForgetAnimation(unsigned short* pnAnimation, float* pfSpeed,
                                   unsigned long* pnLength, void** ppData);
    void RemoveTopFireForgetAnimation();
    void RemoveAllFireForgetAnimations();
    void AttachmentFromServerObject(CSWSObject* pObject);
    CSWSObject* GetServerObject();
    void ClearAllActions();
    void ClearAllQueuedCombatActions();

    BOOL IsModelLoaded();

    enum FadeState
    {
        FADE_STATE_HIDDEN = 0,
        FADE_STATE_VISIBLE = 1,

        FADE_STATE_FADING_IN = 2,
        FADE_STATE_FADING_OUT = 3
    };
    void SetFadeState(unsigned char nState);
    void SetDesiredFadeState(unsigned char nState, BOOL bFade,
                             unsigned long nDelay, unsigned long nDuration);

    BOOL m_bStoneTexture;
    BOOL m_bBarkTexture;
    BOOL m_bShadeTexture;

    BOOL m_bOtherTexture;
    CExoLinkedListNode* m_pAIListPos;
    CSWCArea* m_pArea;
    CSWCArea* GetArea();
    Vector m_vPosition;
    Vector m_vOrientation;
    unsigned long m_nLastUpdateDay;
    unsigned long m_nLastUpdateTime;
    unsigned long m_nTimeDelta;
    unsigned short m_nCurrentAnimation;
    unsigned short m_nQueuedAnimation;
    float m_fAnimationSpeed;
    BOOL m_bOutOfPlace;
    BOOL m_bPlayedOutOfPlace;
    unsigned short m_nLoopingAnimation;
    unsigned short m_nFireForgetCapacity;
    CSWCFireForgetAnimation* m_pFireForgetAnimations;
    unsigned char m_nFireForgetCount;
    int m_nFireForgetTimeLeft;
    CSWCAnimBase* m_pAnimBase;
    CExoLinkedList<CSWCVisualEffectOnObject> m_lstVisualEffects;

    CExoArrayList<unsigned long> m_aObjectIds;

    unsigned long m_nObjectIdState;
    unsigned long m_nFadeStartDay;
    unsigned long m_nFadeStartTime;
    unsigned long m_nFadeDelay;
    unsigned long m_nFadeDuration;
    unsigned char m_nFadeState;
    unsigned char m_nDesiredFadeState;
    BOOL m_bFadeFlag;
    float m_fFadeAlpha;

    BOOL m_bVisibilityUpdated;

    BOOL m_bFadeHold;

    float m_fHeadHitHeight;
    CSWPortrait m_cPortrait;
    unsigned short m_nPortraitId;

    unsigned short m_nIdleAnimation;

    OBJECT_ID m_oidIdleTarget;
    unsigned long m_nIdleDay;
    unsigned long m_nIdleTime;
    CExoSoundSource* m_pVocalization;
    CExoStreamingSoundSource* m_pStreamingSound;
    BOOL m_bVocalizationFlag;
    BOOL m_bShadowsVisible;
    Vector m_vGroundNormal;
    BOOL m_bFadeLocked;
    CExoString m_sFeedbackInfo;
    int m_nFeedbackTime;
    CallBack* m_pQueuedAnimationCallback;
    CSWSObject* m_pServerObject;

    CSWCAnimBase* GetAnimationBase();
    void HidePopUpBubble();
    void KillPopUpBubble();
    void SetPopUpBubbleText(const CExoString& sText, BOOL bShow,
                            float fScale, float fDuration);
    void ShowPopUpBubble(const Vector& vPosition);
    void SetPopUpBubblePortrait(const CResRef& cPortrait);
    void SetPopUpBubbleDefaultText(const CExoString& sText);
    void SetPopUpBubbleDefaultCreatureID(OBJECT_ID oidCreature);
    unsigned short GetCurrentAnimation();
    unsigned short GetLoopingAnimation();
    BOOL EnableBumpedOutShell(CResRef cShell, float fScale);
    BOOL DisableBumpedOutShell();
    BOOL SetMotionBlur(BOOL bMotionBlur);
    void EnableDistortion();
    void DisableDistortion();
    BOOL RestoreEnvMap();
    BOOL RestoreTexture();
    BOOL RestoreTexture(unsigned char nModel);
    BOOL AnimationStationary(unsigned short nAnimation);
    BOOL AnimationPause(unsigned short nAnimation);
    BOOL AnimationWalking(unsigned short nAnimation);
    BOOL AnimationRunning(unsigned short nAnimation);
    BOOL AnimationLooping(unsigned short nAnimation);
    BOOL AnimationPlayOutOfPlace(unsigned short nAnimation);
    BOOL AnimationFireAndForget(unsigned short nAnimation);
    BOOL AnimationOverlay(unsigned short nAnimation);
    BOOL AnimationDialog(unsigned short nAnimation);
    BOOL AnimationDamage(unsigned short nAnimation);
    BOOL AnimationParry(unsigned short nAnimation);
    BOOL AnimationDodge(unsigned short nAnimation);
    BOOL AnimationAttack(unsigned short nAnimation);
    BOOL AnimationHideEquippedItems(unsigned short nAnimation);
    BOOL AbortFireForgetAnimation(BOOL bAbort);
    void SetFeedbackInfo(const CExoString& sFeedback);
    void GetFeedbackInfo(CExoString& sFeedback, unsigned long& nTime);
    void DetachFromServerObject();
    Vector GetCutsceneDummyPosition();
    BOOL SetLoopingAnimation(unsigned short nAnimation);
    BOOL SetAlpha(float fAlpha, unsigned char nFlags);
    float GetAlpha();
    BOOL ReplaceTexture(unsigned char nModel, const CResRef& cOld,
                        const CResRef& cNew, BOOL bRemember);
    BOOL ReplaceTexture(const CResRef& cOld, const CResRef& cNew, BOOL bRemember);
    void SetWind(BOOL bEnabled, float fStrength);

    void UpdateFloatyText();
    void NewVocalization(const CResRef& cVocalization, BOOL bFlag);
    int CalculateProjectileTimeToTarget(const Vector& vTarget, BOOL bFlag);
    void QueuedCallback(CAurObject* pObject, char* sEvent);
    BOOL RemoveAnimation(unsigned short nAnimation);
    void AcquireAnimationBase(CSWCObject* pSource);
    void TestAndReEquipweapons(int nFlag, unsigned short nAnimation);
    void DetachVisualEffectsMatchingHardCodedClass(
        CSWCVisualEffectOnObject* pEffect);
    float GetVisualEffectAlpha();
    float GetFinalFadeAlpha();
    BOOL FadeObject();
    void SetObjectVisibilityOnSetArea(CSWCArea* pArea);
#ifdef _XBOX

    void MenuActionUseSecuritySpike(OBJECT_ID oidItem, CSWCCreature* pCreature);
#endif
};

#endif

#ifndef _CGAMEOBJECT_H_
#define _CGAMEOBJECT_H_

#include "exobase.h"
#include "exoresman.h"
#include "../Math3D/math3d.h"
#include "cobjectid.h"
#include "aimaster.h"
#include "cgameobject_positional.h"
#include "cgameobject_inventory.h"
#include "cgameobject_ai.h"
#include "cgameobject_effects.h"
#include "cgameobject_visualeffects.h"
#include "cgameobject_soundsource.h"

class CResGFF;
class CResStruct;
class CArea;
class CContainer;
class CCreature;
class CProjectile;
class CDoor;
class CTrigger;
class CPlayerCreature;
class CWaypoint;
class CSoundObject;
class CCrowdObject;
class CArtPlaceable;
class CStore;
class CCameraWaypoint;
class CScriptLocation;
class CVisualEffect;
class CAnimBase;
#define GAMEOBJECT_BIT_ACTIVE           0
#define GAMEOBJECT_BIT_UNTARGETABLE     1
#define GAMEOBJECT_BIT_UNSELECTABLE     2
#define GAMEOBJECT_BIT_PLOT             5
#define GAMEOBJECT_BIT_ANIMATION_LOCKED 3
#define GAMEOBJECT_BIT_SCRIPTED_ANIMATION 4
#define GAMEOBJECT_BIT_NO_COLLIDE       6
#define GAMEOBJECT_NUM_DAMAGE_TYPES     4
#define GAMEOBJECT_ROOM_UNKNOWN         -1
#define GAMEOBJECT_ROOM_NONE            -2

///////////////////////////////////////////////////////////////////////////////
//  CGameObject
//
//  The base of every object of the game world. An object is made of parts
//  (position, inventory, AI, effects, visual effects, sound) that the
//  derived classes own; GetCGameObject_<part> returns the part or NULL.
///////////////////////////////////////////////////////////////////////////////
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//

class CGameObject
{
public:
    // What an action tells the queue that runs it:
    // it goes on, it is done, or it is given up
    //
    static const int ACTION_IN_PROGRESS;
    static const int ACTION_COMPLETE;
    static const int ACTION_FAILED;


    static CExoLocString BLANKNAME;
    static Vector HILITE_RED, HILITE_GREEN, HILITE_BLUE, HILITE_CYAN;

    // PC 0x0040ECA0
    BOOL GetBit(unsigned long nBit) const
    {
        EXOASSERT(nBit / 8 < sizeof(m_aBitArray));
        return (m_aBitArray[nBit >> 5] >> (nBit & 31)) & 1;
    }
    void SetBit(unsigned long nBit) { m_aBitArray[nBit >> 5] |= 1 << (nBit & 31); }
    void ClearBit(unsigned long nBit) { m_aBitArray[nBit >> 5] &= ~(1 << nBit); }

    CGameObject();
    virtual ~CGameObject();

    virtual void Clean();
    virtual void Init();
    virtual void Update() { DefaultUpdate(); }
    virtual BOOL AIUpdate() { return TRUE; }

    virtual CContainer* AsCContainer() { return NULL; }
    virtual CCreature* AsCCreature() { return NULL; }
    virtual CProjectile* AsCProjectile() { return NULL; }
    virtual CDoor* AsCDoor() { return NULL; }
    virtual CTrigger* AsCTrigger() { return NULL; }
    virtual CPlayerCreature* AsCPlayerCreature() { return NULL; }
    virtual CArea* AsCArea() { return NULL; }
    virtual CWaypoint* AsCWaypoint() { return NULL; }
    virtual CSoundObject* AsCSoundObject() { return NULL; }
    virtual CCrowdObject* AsCCrowdObject() { return NULL; }
    virtual CArtPlaceable* AsCArtPlaceable() { return NULL; }
    virtual CStore* AsCStore() { return NULL; }
    virtual CCameraWaypoint* AsCCameraWaypoint() { return NULL; }
    // PC 0x004B2C50
    virtual const CExoLocString& GetFullName() { return BLANKNAME; }
    virtual BOOL Load(CResGFF* pRes, CResStruct* pStruct);
    virtual BOOL Save(CResGFF* pRes, CResStruct* pStruct);
    virtual int GetEffectResistance(unsigned long nEffectType, BOOL bIgnoreBlock, unsigned long oidCreator, BOOL& bBlocked) { return 0; }
    virtual void SetPositionFar(const Vector& vPosition, BOOL bHeightCheck) {}

    virtual BOOL GetPositional() { return GetCGameObject_Positional() != NULL; }
    virtual BOOL GetInventory() { return GetCGameObject_Inventory() != NULL; }
    virtual BOOL GetAI() { return GetCGameObject_AI() != NULL; }
    virtual BOOL GetEffects() { return GetCGameObject_Effects() != NULL; }
    virtual BOOL GetVisualEffects() { return GetCGameObject_VisualEffects() != NULL; }
    virtual BOOL GetSoundSource() { return GetCGameObject_SoundSource() != NULL; }

    virtual CGameObject_Positional* GetCGameObject_Positional() { return NULL; }
    virtual CGameObject_Inventory* GetCGameObject_Inventory() { return NULL; }
    virtual CGameObject_AI* GetCGameObject_AI() { return NULL; }
    virtual CGameObject_Effects* GetCGameObject_Effects() { return NULL; }
    virtual CGameObject_VisualEffects* GetCGameObject_VisualEffects() { return NULL; }
    virtual CGameObject_SoundSource* GetCGameObject_SoundSource() { return NULL; }

    virtual void CreateStaticCResObject() = 0;
    virtual BOOL IsUpdateable() { return IsActive(); }
    virtual BOOL IsActive() { return (m_aBitArray[0] >> GAMEOBJECT_BIT_ACTIVE) & 1; }
    virtual void SetId(const CObjectId& oidSelf) { m_oidSelf.m_nId = oidSelf.GetId(); }
    virtual void EventHandler(unsigned long nEventId, CObjectId oidCaller, CAIVariantData cData, unsigned long nCalendarDay, unsigned long nTimeOfDay) {}
    virtual void DetermineRoom();
    virtual BOOL GetDead() { return FALSE; }
    virtual BOOL GetIsObjectValid() { return TRUE; }
    virtual void Activate();
    virtual void Deactivate(BOOL bKeepActive);
    virtual void Hilite() {}
    virtual void Unhilite() {}
    virtual BOOL GetActionPoint(int nAction, Vector& vPoint, Vector& vOrientation) { return FALSE; }
    virtual CResRef* GetScript(int nScript) { return NULL; }
    virtual unsigned char GetGender() { return 0; }
    virtual void SetLastDamageAmount(int nDamageType, int nAmount);
    virtual CAnimBase* GetAnimBase() { return NULL; }
    virtual unsigned long GetAnimModFlags() { return 0; }
    virtual unsigned long GetAnimGroupsBlocked() { return 0; }
    virtual bool HasCollisionVolume() { return false; }
    virtual float GetPersonalSpace() { return 0.1f; }

    void SetParents();
    CArea* GetArea();
    void DefaultUpdate();
    CScriptLocation GetScriptLocation();
    int GetLastDamageAmountByType(int nDamageType);
    static BOOL SameCombatArea(CObjectId oidFirst, CObjectId oidSecond);
    void ClearAllEffects();
    void NoSeriously_ClearALLEffects()
    {
        if (GetCGameObject_Effects())
        {
            ClearAllEffects();
            GetCGameObject_Effects()->Clean();
        }
    }
    void DestroyStaticCResObject()
    {
        if (m_pStaticCResObject)
        {
            m_pStaticCResObject->Release();
            if (!g_pExoResMan->ReleaseResObject(m_pStaticCResObject))
            {
                if (m_pStaticCResObject)
                {
                    delete m_pStaticCResObject;
                }
            }
            m_pStaticCResObject = NULL;
        }
    }

    const CObjectId& GetId() const { return m_oidSelf; }
    CObjectId GetAreaId() const
    {
        CObjectId oidSelf(m_oidSelf);
        return CObjectId(oidSelf.GetArea(), OBJECT_TYPE_AREA, oidSelf.GetArea(), FALSE, TRUE, 1);
    }
    const CResRef& GetResRef() const { return m_cResRef; }
    void SetResRef(CResRef cResRef) { m_cResRef = cResRef; }
    const CExoString& GetTag() const { return m_sTag; } void SetTag(const CExoString& sTag) { m_sTag = sTag; }
    int GetRoom() const { return m_nRoom; }

    unsigned long m_aBitArray[1];       // +4, the object bits (GAMEOBJECT_BIT_)
    CObjectId m_oidSelf;                // +8
    CResRef m_cResRef;                  // +12
    CRes* m_pStaticCResObject;          // +28, the template resource of the object
    CExoString m_sTag;                  // +32
    CObjectId m_oidLastAttacker;        // +44
    CObjectId m_oidLastTarget;          // +48
    int* m_pnLastDamageAmount;          // +52, GAMEOBJECT_NUM_DAMAGE_TYPES amounts
    int m_nRoom;                        // +56
    BOOL m_bClearingEffects;             // +60
    BOOL IsConversationEntrySkippable() { if (GetCGameObject_AI()) { CConversation* pConversation = GetCGameObject_AI()->m_pConversation; if (pConversation && pConversation->m_pEntries && pConversation->m_nCurrentEntry < pConversation->m_nEntries) { return pConversation->m_pEntries[pConversation->m_nCurrentEntry].m_bSkippable; } } return FALSE; } // PC 0x0055BB50
    BOOL IsConversationPaused() { if (GetCGameObject_AI()) { return GetCGameObject_AI()->m_nConversationResumeCount > 0; } return FALSE; }  // PC 0x0055BB90
    BOOL GetConversationAlienVOSkip() { if (GetCGameObject_AI()) { return GetCGameObject_AI()->GetConversationAlienVOSkip(); } return FALSE; }
    BOOL IsInConversation() { if (GetCGameObject_AI()) { return GetCGameObject_AI()->IsInConversation(); } return FALSE; }
    void SetOrientation(const Vector& vOrientation) { if (GetCGameObject_Positional()) { GetCGameObject_Positional()->SetOrientation(vOrientation); } }
    // PC 0x004186E0
    unsigned long GetConversationOwner() { if (GetCGameObject_AI()) { return GetCGameObject_AI()->m_oidConversationOwner; } return 0xFFFFFFFF; }
    CVOSoundBank* GetVOSoundBank() { return GetCGameObject_AI()->m_pVOSoundBank; }
    // PC 0x0045BF90
    unsigned long GetLockOnTarget() { if (GetCGameObject_AI()) { return GetCGameObject_AI()->GetLockOnTarget().m_nId; } return 0xFFFFFFFF; } void ClearAllActions() { if (GetCGameObject_AI()) { GetCGameObject_AI()->ClearAllActions(); } }

    // PC 0x004A7E20
    BOOL RunConversationOneLiner(const CExoString& sDialog, unsigned long oidTarget, BOOL bPlayAnimation) { if (GetCGameObject_AI()) { return GetCGameObject_AI()->RunConversationOneLiner(sDialog, oidTarget, bPlayAnimation); } return FALSE; }
    BOOL GetActive() { return GetBit(GAMEOBJECT_BIT_ACTIVE); } BOOL GetUntargetable() { return (m_aBitArray[0] >> GAMEOBJECT_BIT_UNTARGETABLE) & 1; } BOOL GetAnimationLocked() { return (m_aBitArray[0] >> GAMEOBJECT_BIT_ANIMATION_LOCKED) & 1; } BOOL GetPlotFlag() { return (m_aBitArray[0] >> GAMEOBJECT_BIT_PLOT) & 1; } void SetPlotFlag(BOOL bPlotFlag) { if (bPlotFlag) { m_aBitArray[0] |= (1 << GAMEOBJECT_BIT_PLOT); } else { m_aBitArray[0] &= ~(1 << GAMEOBJECT_BIT_PLOT); } }

    const Vector& GetPosition() { EXOASSERTMSG(GetCGameObject_Positional(), "CGameObject::GetPosition() Object does not have positional data"); return GetCGameObject_Positional()->GetPosition(); }
    void SetPosition(const Vector& vPosition) { GetCGameObject_Positional()->SetPosition(vPosition); }
    const Vector& GetOrientation() { EXOASSERTMSG(GetCGameObject_Positional(), "CGameObject::GetPosition() Object does not have positional data"); return GetCGameObject_Positional()->GetOrientation(); }
    // PC 0x00479B50
    void Effects_ApplyEffect(CGameEffect* pEffect, BOOL bLoadingGame, BOOL bDelayed) { if (GetCGameObject_Effects()) { GetCGameObject_Effects()->ApplyEffect(pEffect, bLoadingGame, bDelayed); } }
    // PC 0x00479B90
    void Effects_SetUpdatingEffects(BOOL bUpdatingEffects) { if (GetCGameObject_Effects()) { GetCGameObject_Effects()->m_bUpdatingEffects = bUpdatingEffects; } }
    // PC 0x00479BC0
    BOOL GetAIActive()
    {
        if (!GetCGameObject_AI())
        {
            return FALSE;
        }
        return GetCGameObject_AI()->m_bAIActive;
    }
    void AddAction(unsigned long nActionType, unsigned short nGroupId, unsigned long nParamType1 = 0, void* pParameter1 = NULL, unsigned long nParamType2 = 0, void* pParameter2 = NULL, unsigned long nParamType3 = 0, void* pParameter3 = NULL, unsigned long nParamType4 = 0, void* pParameter4 = NULL, unsigned long nParamType5 = 0, void* pParameter5 = NULL, unsigned long nParamType6 = 0, void* pParameter6 = NULL, unsigned long nParamType7 = 0, void* pParameter7 = NULL, unsigned long nParamType8 = 0, void* pParameter8 = NULL, unsigned long nParamType9 = 0, void* pParameter9 = NULL, unsigned long nParamType10 = 0, void* pParameter10 = NULL, unsigned long nParamType11 = 0, void* pParameter11 = NULL, unsigned long nParamType12 = 0, void* pParameter12 = NULL)
    {
        if (GetCGameObject_AI())
        {
            GetCGameObject_AI()->AddAction(nActionType, nGroupId, nParamType1, pParameter1, nParamType2, pParameter2, nParamType3, pParameter3, nParamType4, pParameter4, nParamType5, pParameter5, nParamType6, pParameter6, nParamType7, pParameter7, nParamType8, pParameter8, nParamType9, pParameter9, nParamType10, pParameter10, nParamType11, pParameter11, nParamType12, pParameter12);
        }
    }
    void AddActionToFront(unsigned long nActionType, unsigned short nGroupId, unsigned long nParamType1 = 0, void* pParameter1 = NULL, unsigned long nParamType2 = 0, void* pParameter2 = NULL, unsigned long nParamType3 = 0, void* pParameter3 = NULL, unsigned long nParamType4 = 0, void* pParameter4 = NULL, unsigned long nParamType5 = 0, void* pParameter5 = NULL, unsigned long nParamType6 = 0, void* pParameter6 = NULL, unsigned long nParamType7 = 0, void* pParameter7 = NULL, unsigned long nParamType8 = 0, void* pParameter8 = NULL, unsigned long nParamType9 = 0, void* pParameter9 = NULL, unsigned long nParamType10 = 0, void* pParameter10 = NULL, unsigned long nParamType11 = 0, void* pParameter11 = NULL, unsigned long nParamType12 = 0, void* pParameter12 = NULL)
    {
        if (GetCGameObject_AI())
        {
            GetCGameObject_AI()->AddActionToFront(nActionType, nGroupId, nParamType1, pParameter1, nParamType2, pParameter2, nParamType3, pParameter3, nParamType4, pParameter4, nParamType5, pParameter5, nParamType6, pParameter6, nParamType7, pParameter7, nParamType8, pParameter8, nParamType9, pParameter9, nParamType10, pParameter10, nParamType11, pParameter11, nParamType12, pParameter12);
        }
    }
    // PC 0x00401040
    int GetAILevel() { if (!GetCGameObject_AI()) { return -1; } return GetCGameObject_AI()->GetAILevel(); }
    // PC 0x00401060
    void SetAILevel(int nAILevel) { if (GetCGameObject_AI()) { GetCGameObject_AI()->m_nAILevel = nAILevel; } } void SetAIActive(BOOL bAIActive) { if (GetCGameObject_AI()) { GetCGameObject_AI()->m_bAIActive = bAIActive; } }
    // PC 0x00479D40
    BOOL GetHasDelayedConversation() { if (GetCGameObject_AI()) { return GetCGameObject_AI()->m_bDelayedConversation; } return FALSE; }
    // PC 0x00401080
    void SetHasDelayedConversation(BOOL bDelayedConversation) { if (GetCGameObject_AI()) { GetCGameObject_AI()->m_bDelayedConversation = bDelayedConversation; } }
    // PC 0x00479D60
    unsigned long GetDelayedConversation() { if (GetCGameObject_AI()) { return GetCGameObject_AI()->m_oidDelayedConversation; } return 0xFFFFFFFF; }
    CResRef GetConversationResRef() { if (GetCGameObject_AI()) { return GetCGameObject_AI()->m_cConversation; } return CResRef(""); }
    // PC 0x00479DD0
    BOOL GetConversationOneLiner() { if (GetCGameObject_AI()) { return GetCGameObject_AI()->m_bConversationOneLiner; } return TRUE; }
    BOOL GetConversationInterruptable() { if (GetCGameObject_AI()) { return GetCGameObject_AI()->GetConversationInterruptable(); } return TRUE; } // PC 0x004D8EB0
    // PC 0x004D8ED0
    void AI_ResumeConversation(int nResumes) { if (GetCGameObject_AI()) { CGameObject_AI* pAI = GetCGameObject_AI(); if (nResumes > 0) { pAI->m_nConversationResumeCount -= min(pAI->m_nConversationResumeCount, (unsigned long)nResumes); } } }
    BOOL HasConversationPlayer() { if (GetCGameObject_AI()) { CConversation* pConversation = GetCGameObject_AI()->m_pConversation; if (pConversation) { return pConversation->m_oidPlayer != 0xFFFFFFFF; } } return FALSE; } // PC 0x004D8F10
    // PC 0x004D8F40
    BOOL AI_RemoveObjectFromConversation(unsigned long oidObject) { if (!GetCGameObject_AI()) { return TRUE; } return GetCGameObject_AI()->RemoveObjectFromConversation(oidObject); }
    // PC 0x00479DF0
    void SetConversationResumeCount(int nResumeCountRequired) { if (GetCGameObject_AI()) { GetCGameObject_AI()->SetConversationResumeCount(nResumeCountRequired); } }
    // PC 0x00479E20
    CExoString GetCameraTagEntry() { if (GetCGameObject_AI()) { return GetCGameObject_AI()->GetCameraTagEntry(); } return CExoString(""); }
    // PC 0x00479E70
    CExoString GetCameraTagReplies() { if (GetCGameObject_AI()) { return GetCGameObject_AI()->GetCameraTagReplies(); } return CExoString(""); }
    // PC 0x00479EC0
    BOOL StartConversation(unsigned long oidTarget, const CResRef& cDialog, BOOL bPrivate, BOOL bOneLiner) { if (GetCGameObject_AI()) { return GetCGameObject_AI()->StartConversation(oidTarget, cDialog, bPrivate, bOneLiner); } return FALSE; }
    void SetLockOrientationToObject(unsigned long oidTarget) { if (GetCGameObject_AI()) { GetCGameObject_AI()->SetLockOrientationToObject(oidTarget); } }
    void SetConversationOwner(unsigned long oidOwner) { if (GetCGameObject_AI()) { GetCGameObject_AI()->SetConversationOwner(oidOwner); } }
    void StopConversation() { if (GetCGameObject_AI()) { GetCGameObject_AI()->StopConversation(); } } void SetConversationAutoFace(BOOL bAutoFace) { if (GetCGameObject_AI()) { GetCGameObject_AI()->SetConversationAutoFace(bAutoFace); } } void SetConversationOwnerForCamera(unsigned long oidOwner) { if (GetCGameObject_AI()) { GetCGameObject_AI()->SetConversationOwnerForCamera(oidOwner); } }
    void SetConversationDelay(float fDelay, unsigned long oidSpeaker) { if (GetCGameObject_AI()) { GetCGameObject_AI()->SetConversationDelay(fDelay, oidSpeaker); } }
    // PC 0x0044CFC0
    BOOL SendConversationEntry(unsigned long nEntry, BOOL bOneLiner) { if (GetCGameObject_AI()) { return GetCGameObject_AI()->SendConversationEntry(nEntry, bOneLiner); } return FALSE; }
    // PC 0x0044CFF0
    BOOL ReplyConversation(BOOL bPlayer, unsigned long nReply, BOOL bEscape, unsigned long nEntry) { if (GetCGameObject_AI()) { return GetCGameObject_AI()->ReplyConversation(bPlayer, nReply, bEscape, nEntry); } return FALSE; }
    void DisplayFloatingText(const CExoLocString& sText, unsigned long oidListener, unsigned char nGender, const CExoString& sSound, BOOL bQueue, float& fDuration, BOOL bShowPanel, BOOL bBark, BOOL bSkippable, BOOL bVisible, BOOL bAutoSkip) { if (GetCGameObject_AI()) { GetCGameObject_AI()->DisplayFloatingText(sText, oidListener, nGender, sSound, bQueue, fDuration, bShowPanel, bBark, bSkippable, bVisible, bAutoSkip); } }
    // PC 0x00479F00
    Vector GetSpellTargetPosition() { if (GetCGameObject_AI()) { return GetCGameObject_AI()->m_vLockOrientation; } return Vector(0.0f, 0.0f, 0.0f); }

    void SoundObject_UpdateSoundSourcePosition() { EXOASSERTMSG(GetCGameObject_SoundSource(), "CGameObject::SoundObject_UpdateSoundSourcePosition() Object does not have soundobject data"); GetCGameObject_SoundSource()->UpdatePosition(); }
    BOOL SoundSource_PlayCue(CSoundCue* pCue, const CExoString& sCue, unsigned long nFlags, float fVolume) { EXOASSERTMSG(GetCGameObject_SoundSource(), "CGameObject::SoundSource_PlayCue() Object does not have soundobject data"); return GetCGameObject_SoundSource()->PlayCue(pCue, sCue, nFlags, fVolume, FALSE); }
    void SoundSource_PlayOneShotCue(const CExoString& sCue, unsigned long nFlags = SOUND_CUE_DEFAULT_FLAGS) { EXOASSERTMSG(GetCGameObject_SoundSource(), "CGameObject::SoundSource_PlayOneShotCue() Object does not have soundobject data"); GetCGameObject_SoundSource()->PlayOneShotCue(sCue, nFlags); }
    BOOL SoundSource_SetSoundSet(const CExoString& sSoundSet) { EXOASSERTMSG(GetCGameObject_SoundSource(), "CGameObject::SoundSource_SetSoundSet() Object does not have soundobject data"); return GetCGameObject_SoundSource()->SetSoundSet(sSoundSet); }
    void SoundSource_PlayStyleSwitchSound(const CExoString& sEntry) { EXOASSERTMSG(GetCGameObject_SoundSource(), "CGameObject::SoundSource_PlayStyleSwitchSound() Object does not have soundobject data"); GetCGameObject_SoundSource()->PlaySoundSet(sEntry, TRUE, 10); }
    void SoundSource_PlaySoundSetEntry(const CExoString& sEntry) { EXOASSERTMSG(GetCGameObject_SoundSource(), "CGameObject::SoundSource_PlayStyleSwitchSound() Object does not have soundobject data"); GetCGameObject_SoundSource()->PlaySoundSet(sEntry, FALSE, 10); }
    void SoundSource_PlaySoundSet(int nEntry) { EXOASSERTMSG(GetCGameObject_SoundSource(), "CGameObject::SoundSource_PlaySoundSet() Object does not have soundobject data"); GetCGameObject_SoundSource()->PlaySoundSet(nEntry); }
    //
    //
    //
    //
    BOOL VisualEffect_Create(unsigned short nVisualEffect, BOOL bOneShot, EffectLodability eLod, unsigned long nDuration, int nAngle, unsigned long oidCreator, const CExoString& sCreatorNode, const CExoString& sTargetNode, const Vector& vOffset) { EXOASSERTMSG(GetCGameObject_VisualEffects(), "CGameObject::VisualEffect_Create() Object does not have visual effect data"); return GetCGameObject_VisualEffects()->Create(nVisualEffect, bOneShot, eLod, nDuration, nAngle, oidCreator, sCreatorNode, sTargetNode, vOffset); }
    BOOL VisualEffect_CreateInArea(unsigned short nVisualEffect, BOOL bOneShot, EffectLodability eLod, const Vector& vPosition, unsigned long nDuration = 0, int nAngle = 0) { EXOASSERTMSG(GetCGameObject_VisualEffects(), "CGameObject::VisualEffect_CreateInArea() Object does not have visual effect data"); return GetCGameObject_VisualEffects()->CreateInArea(nVisualEffect, bOneShot, eLod, vPosition, nDuration, nAngle); }
    void VisualEffect_Destroy(unsigned short nVisualEffect) { EXOASSERTMSG(GetCGameObject_VisualEffects(), "CGameObject::VisualEffect_Destroy() Object does not have visual effect data"); GetCGameObject_VisualEffects()->Destroy(nVisualEffect); }
    void VisualEffect_DestroyAll() { EXOASSERTMSG(GetCGameObject_VisualEffects(), "CGameObject::VisualEffect_DestroyAll() Object does not have visual effect data"); GetCGameObject_VisualEffects()->KillAllVisualEffects(); }
};

#endif

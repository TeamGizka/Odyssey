#ifndef __NWSPLACEABLE_H__
#define __NWSPLACEABLE_H__

class CItemRepository;
class CResGFF;
class CResRef;
class CResStruct;
class CSWCObject;
class CSWCPlaceable;
class CSWSArea;
class CSWSItem;
class CSWSObjectActionNode;
class CSWSTrigger;
class CWalkHitInfo;
class Quaternion;
class Vector;
#include "exobase.h"
#include "math3d.h"
#include "nwsobject.h"
#include "SWCollisionMesh.h"

class CSWSPlaceable : public CSWSObject
{
public:

    enum { HEARTBEAT_INTERVAL = 6000 };

    enum
    {
        BODY_BAG_LOW_HARDNESS_APPEARANCE = 217,
        BODY_BAG_DESCRIPTION_STRREF = 38612,
        BODY_BAG_HIT_POINTS = 15,
        BODY_BAG_DISARM_DC = 15,
        BODY_BAG_OPEN_LOCK_DC = 18,
        BODY_BAG_FORTITUDE_SAVE = 16
    };

    enum
    {
        SCRIPT_ONCLOSED,
        SCRIPT_ONDAMAGED,
        SCRIPT_ONDEATH,
        SCRIPT_ONDISARM,
        SCRIPT_ONHEARTBEAT,
        SCRIPT_ONINVDISTURBED,
        SCRIPT_ONLOCK,
        SCRIPT_ONMELEEATTACKED,
        SCRIPT_ONOPEN,
        SCRIPT_ONSPELLCASTAT,
        SCRIPT_ONTRAPTRIGGERED,
        SCRIPT_ONUNLOCK,
        SCRIPT_ONUSED,
        SCRIPT_ONUSERDEFINED,
        SCRIPT_ONDIALOG,
        SCRIPT_ONENDDIALOGUE,
        SCRIPT_ONFAILTOOPEN,
        NUM_SCRIPTS
    };

    CSWSPlaceable(OBJECT_ID oidSelf);
    CExoString* GetScriptName(int nScript)
    {
        if (nScript < 0 || nScript >= NUM_SCRIPTS)
            return NULL;
        return &m_sScripts[nScript];
    }
    void SetScript(int nScript, const CExoString& sScript) { m_sScripts[nScript] = sScript; }

    enum AnimationState
    {
        ANIMATION_STATE_BASE = 0,
        ANIMATION_STATE_OPEN,
        ANIMATION_STATE_CLOSED,
        ANIMATION_STATE_DESTROYED,
        ANIMATION_STATE_ACTIVATE,
        ANIMATION_STATE_DEACTIVATE
    };

#ifdef _XBOX
    unsigned long GetAppearance() { return m_nAppearance; }
#endif
    int GetFactionId() { return m_nFaction; }
    void SetFactionId(int nFaction) { m_nFaction = nFaction; }
    unsigned char GetTrapType() { return m_nTrapType; }
    unsigned char GetOpenLockDC();
    unsigned char GetDetectDC();
    unsigned char GetDisarmDC();
    void SetFlagged(unsigned char bFlagged) { m_bTrapFlagged = bFlagged; }
    unsigned char GetFlagged() { return m_bTrapFlagged; }
    BOOL GetTrapFlag() { return m_nTrapFlag; }
    CExoArrayList<OBJECT_ID>* GetCreatureList() { return &m_poidCreatures; }
    unsigned char GetBodyBag() { return m_nBodyBag; }
    BOOL GetGroundPile() { return m_bGroundPile; }
    BOOL GetIsBodyBag() { return m_bIsBodyBag; }
    BOOL GetIsCorpse() { return m_bIsCorpse; }
    BOOL GetMeshBoundingBox(Vector& vMin, Vector& vMax) { return m_cSurfaceMesh.GetMeshBoundingBox(vMin, vMax); }
    void SetLocked(BOOL bLocked) { m_bLocked = bLocked; }
    virtual ~CSWSPlaceable();
    virtual CSWSPlaceable* AsSWSPlaceable()  // PC 0x00698BD0 GOG 0x00698980 Xbox 0x0025DD00
    {
        return this;
    }
    virtual BOOL GetDead();
    virtual void AIUpdate();
    virtual void EventHandler(unsigned long nEventId, OBJECT_ID oidCaller,
                              void* pEventData, unsigned long nCalendarDay,
                              unsigned long nTimeOfDay);
    virtual CExoLocString& GetFirstName()  // PC 0x00587F40 GOG 0x00587FC0 Xbox 0x0021EC90
    {
        return m_lsLocName;
    }
    virtual CResRef GetDialogResref()  // PC 0x00587F50 GOG 0x00587FD0 Xbox 0x002217A0
    {
        return m_cConversation;
    }
    virtual void DoDamage(int nDamage);
    virtual unsigned long GetEffectSpellId()  // PC 0x00587F80 GOG 0x00588000 Xbox 0x002217D0
    {
        return m_EffectSpellId;
    }
    virtual void SetEffectSpellId(unsigned long nSpellId)  // Xbox 0x002217E0
    {
        m_EffectSpellId = nSpellId;
    }

    void PostProcess();
    void RemoveFromArea();
    BOOL RemoveItem(CSWSItem* pItem);
    BOOL AcquireItem(CSWSItem** ppItem, OBJECT_ID oidPossessor,
                     BOOL bDisplayFeedback);
    CSWCPlaceable* GetClientPlaceable();
    Vector GetNearestActionPoint(const Vector& vPosition);
    BOOL AddCastSpellActions(unsigned long nSpellId, int nMultiClass,
                             const Vector& vTarget, OBJECT_ID oidTarget,
                             BOOL bFake = FALSE, unsigned char nProjectilePathType = 0);
    unsigned long AIActionCastSpell(CSWSObjectActionNode* pNode);
    void SetLightIsOn(BOOL bLightIsOn);
    BOOL GetLightIsOn();
    int GetBodyBagAppearance();
    BOOL NoNonWalkPolys(const Vector& vStart, const Vector& vEnd,
                        const float& fDistance, const float& fWidth,
                        const float& fHeight, CWalkHitInfo* pWalkHitInfo);
    void SetOrientation(const Quaternion& qOrientation);
    void OnEndDialog(CSWSObject* pObject);
    unsigned long GetItemCount(BOOL bDropableOnly = TRUE);
    BOOL LoadPlaceable(CResGFF* pRes, CResStruct* pStruct, BOOL bLoadState);
    BOOL LoadBodyBag(int nAppearance);
    BOOL SavePlaceable(CResGFF* pRes, CResStruct* pStruct);
    void AddToArea(CSWSArea* pArea, const Vector& vPosition, BOOL bRunScripts);
    void OpenInventory(OBJECT_ID oidOpener, BOOL bAnimate);
    void CloseInventory(OBJECT_ID oidCloser, BOOL bUpdatePlayer = TRUE);
    void ClosePlaceableForAllPlayers();
    BOOL LoadFromTemplate(const CResRef& cResRef, BOOL bLoadState);
    unsigned long AcquireItemsFromObject(OBJECT_ID oidSource, BOOL bDropableOnly = TRUE);
    void DropItemsIntoArea();

    CExoLocString m_lsLocName;
    unsigned long m_nAppearance;
    CExoLocString m_lsDescription;
    int m_nFaction;
    CResRef m_cConversation;
    BOOL m_bInterruptable;
    BOOL m_bGroundPile;
    unsigned char m_nHardness;
    float m_fBearing;
    BOOL m_bLocked;
    CExoString m_sKeyName;
    BOOL m_bKeyRequired;
    BOOL m_bAutoRemoveKey;
    unsigned char m_nOpenLockDC;
    unsigned char m_nCloseLockDC;
    unsigned char m_nOpenLockDiff;
    char m_nOpenLockDiffMod;
    int m_nOwnerDemolitionsSkill;
    unsigned char m_bUseTweakColor;
    unsigned long m_nTweakColor;
    unsigned char m_nTrapDetectDC;
    int m_nTrapFlag;
    unsigned char m_nDisarmDC;
    BOOL m_bTrapDisarmable;
    BOOL m_bTrapDetectable;
    BOOL m_bTrapOneShot;

    BOOL m_bTrapFlagged;
    unsigned char m_nTrapType;
    CExoString m_sScripts[NUM_SCRIPTS];
    unsigned char m_nFortSave;
    unsigned char m_nWillSave;
    unsigned char m_nReflexSave;
    CExoArrayList<OBJECT_ID> m_poidCreatures;
    BOOL m_bHasInventory;
    BOOL m_bUseable;
    BOOL m_bPickable;
    BOOL m_bLockable;
    BOOL m_bDieWhenEmpty;
    BOOL m_bOpen;
    BOOL m_bPreciseUse;
    BOOL m_bHostile;
    int m_nStaticBoundingBox;
    unsigned long m_nLastHeartbeatScriptCalendarDay;
    unsigned long m_nLastHeartbeatScriptTimeOfDay;
    OBJECT_ID m_oidLastOpenedBy;
    OBJECT_ID m_oidLastClosedBy;
    OBJECT_ID m_oidLastUsedBy;
    OBJECT_ID m_oidLastTriggeredBy;
    OBJECT_ID m_oidLastDisarmedBy;
    OBJECT_ID m_oidLastLockedBy;
    OBJECT_ID m_oidLastUnlockedBy;
    CItemRepository* m_pcItemRepository;

    unsigned short m_nInventoryIndex;
    unsigned short m_nInventoryContainerIndex;
    OBJECT_ID m_oidInventoryContainer;

    unsigned short GetInventoryIndex() { return m_nInventoryIndex; }
    void SetInventoryIndex(unsigned short nIndex) { m_nInventoryIndex = nIndex; }
    unsigned short GetInventoryContainerIndex() { return m_nInventoryContainerIndex; }
    void SetInventoryContainerIndex(unsigned short nIndex) { m_nInventoryContainerIndex = nIndex; }
    OBJECT_ID GetInventoryContainer() { return m_oidInventoryContainer; }
    void SetInventoryContainer(OBJECT_ID oidContainer) { m_oidInventoryContainer = oidContainer; }
    CResRef m_cTemplateResRef;
    unsigned long m_EffectSpellId;
    BOOL m_bLightIsOn;
    BOOL m_bLightStateChanged;
    unsigned char m_nBodyBag;
    BOOL m_bStatic;

    BOOL m_bDynamic;
    CSWPlaceableSurfaceMesh m_cSurfaceMesh;
    Quaternion m_qOrientation;
    int m_n438;
    int m_nComputerUseBonus;
    BOOL m_bIsBodyBag;
    BOOL m_bIsBodyBagVisible;
    OBJECT_ID m_oidBodyBagCreature;
    BOOL m_bIsCorpse;

    BOOL m_bInventoryOpening;
    CSWSTrigger* m_pTrapTrigger;
    void ApplyComputerSpikeBonus(unsigned long);
};

#endif

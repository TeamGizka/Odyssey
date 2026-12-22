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
        NUM_SCRIPTS
    };

    CSWSPlaceable(unsigned long oidSelf);
    CExoString* GetScriptName(int nScript)
    {
        if (nScript < 0 || nScript >= NUM_SCRIPTS)
            return NULL;
        return &m_sScripts[nScript];
    }

    enum AnimationState
    {
        ANIMATION_STATE_BASE = 0,
        ANIMATION_STATE_OPEN,
        ANIMATION_STATE_CLOSED,
        ANIMATION_STATE_DESTROYED,
        ANIMATION_STATE_ACTIVATE,
        ANIMATION_STATE_DEACTIVATE
    };

    int GetFactionId() { return m_nFaction; }
    unsigned char GetTrapType() { return m_nTrapType; }
    unsigned char GetDisarmDC() { return m_nDisarmDC; }
    void SetFlagged(unsigned char bFlagged) { m_bTrapFlagged = bFlagged; }
    unsigned char GetFlagged() { return m_bTrapFlagged; }
    BOOL GetTrapFlag() { return m_nTrapFlag; }
    CExoArrayList<unsigned long>* GetCreatureList() { return &m_poidCreatures; }
    unsigned char GetBodyBag() { return m_nBodyBag; }
    BOOL GetGroundPile() { return m_bGroundPile; }
    BOOL GetIsBodyBag() { return m_bIsBodyBag; }
    BOOL GetIsCorpse() { return m_bIsCorpse; }
    void SetLocked(BOOL bLocked) { m_bLocked = bLocked; }
    virtual ~CSWSPlaceable();
    virtual CSWSPlaceable* AsSWSPlaceable()  // PC 0x00641DB0
    {
        return this;
    }
    virtual BOOL GetDead();
    virtual void AIUpdate();
    virtual void EventHandler(unsigned long nEventId, unsigned long oidCaller,
                              void* pEventData, unsigned long nCalendarDay,
                              unsigned long nTimeOfDay);
    virtual CResRef GetDialogResref()  // PC 0x00585620  Xbox 0x00207F00
    {
        return m_cConversation;
    }
    virtual CExoLocString* GetFirstName()  // PC 0x0058ED60  Xbox 0x00207EF0
    {
        return &m_lsLocName;
    }
    virtual void DoDamage(int nDamage);
    virtual unsigned long GetEffectSpellId()  // PC 0x00585650  Xbox 0x00207F30
    {
        return m_EffectSpellId;
    }
    virtual void SetEffectSpellId(unsigned long nSpellId)  // PC 0x00585660  Xbox 0x00207F40
    {
        m_EffectSpellId = nSpellId;
    }

    void PostProcess();
    void RemoveFromArea();
    BOOL RemoveItem(CSWSItem* pItem);
    BOOL AcquireItem(CSWSItem** ppItem, unsigned long oidPossessor,
                     BOOL bDisplayFeedback);
    CSWCPlaceable* GetClientPlaceable();
    Vector GetNearestActionPoint(const Vector& vPosition);
    BOOL AddCastSpellActions(unsigned long nSpellId, int nMultiClass,
                             const Vector& vTarget, unsigned long oidTarget,
                             BOOL bFake, unsigned char nProjectilePathType);
    unsigned long AIActionCastSpell(CSWSObjectActionNode* pNode);
    void SetLightIsOn(BOOL bLightIsOn);
    BOOL GetLightIsOn();
    unsigned char GetBodyBagAppearance();
    int NoNonWalkPolys(const Vector& vStart, const Vector& vEnd,
                       const float& fDistance, const float& fWidth,
                       const float& fHeight, CWalkHitInfo* pWalkHitInfo);
    void SetOrientation(const Quaternion& qOrientation);
    void OnEndDialog(CSWSObject* pObject);
    unsigned long GetItemCount(BOOL bDropableOnly);
    BOOL LoadPlaceable(CResGFF* pRes, CResStruct* pStruct, BOOL bLoadState);
    BOOL LoadBodyBag(unsigned char nAppearance);
    BOOL SavePlaceable(CResGFF* pRes, CResStruct* pStruct);
    void AddToArea(CSWSArea* pArea, const Vector& vPosition, BOOL bLoadingGame);
    void OpenInventory(unsigned long oidOpener, BOOL bAnimate);
    void CloseInventory(unsigned long oidCloser, BOOL bUpdatePlayer);
    void ClosePlaceableForAllPlayers();
    BOOL LoadFromTemplate(const CResRef& cResRef, BOOL bLoadState);
    unsigned long AcquireItemsFromObject(unsigned long oidSource, BOOL bDropableOnly);
    void DropItemsIntoArea();

    CExoLocString m_lsLocName;
    unsigned char m_nAppearance;
    char m_aUnmapped231[0x3];
    CExoLocString m_lsDescription;
    int m_nFaction;
    CResRef m_cConversation;
    BOOL m_bInterruptable;
    BOOL m_bGroundPile;
    unsigned char m_nHardness;
    char m_aUnmapped259[0x3];
    float m_fBearing;
    BOOL m_bLocked;
    CExoString m_sKeyName;
    BOOL m_bKeyRequired;
    BOOL m_bAutoRemoveKey;
    unsigned char m_nOpenLockDC;
    unsigned char m_nCloseLockDC;
    unsigned char m_nTrapDetectDC;
    char m_aUnmapped277[0x1];
    int m_nTrapFlag;
    unsigned char m_nDisarmDC;
    char m_aUnmapped27D[0x3];
    BOOL m_bTrapDisarmable;
    BOOL m_bTrapDetectable;
    BOOL m_bTrapOneShot;

    BOOL m_bTrapFlagged;
    unsigned char m_nTrapType;
    char m_aUnmapped291[0x3];
    CExoString m_sScripts[NUM_SCRIPTS];
    unsigned char m_nFortSave;
    unsigned char m_nWillSave;
    unsigned char m_nReflexSave;
    char m_aUnmapped317[0x1];
    CExoArrayList<unsigned long> m_poidCreatures;
    BOOL m_bHasInventory;
    BOOL m_bUseable;
    int m_n32C;
    BOOL m_bLockable;
    BOOL m_bDieWhenEmpty;
    BOOL m_bOpen;
    BOOL m_bPreciseUse;
    BOOL m_bHostile;
    int m_nStaticBoundingBox;
    unsigned long m_nLastHeartbeatScriptCalendarDay;
    unsigned long m_nLastHeartbeatScriptTimeOfDay;
    unsigned long m_oidLastOpenedBy;
    unsigned long m_oidLastClosedBy;
    unsigned long m_oidLastUsedBy;
    unsigned long m_oidLastTriggeredBy;
    unsigned long m_oidLastDisarmedBy;
    unsigned long m_oidLastLockedBy;
    unsigned long m_oidLastUnlockedBy;
    CItemRepository* m_pcItemRepository;

    unsigned short m_nInventoryIndex;
    unsigned short m_nInventoryContainerIndex;
    unsigned long m_oidInventoryContainer;

    unsigned short GetInventoryIndex() { return m_nInventoryIndex; }
    void SetInventoryIndex(unsigned short nIndex) { m_nInventoryIndex = nIndex; }
    unsigned short GetInventoryContainerIndex() { return m_nInventoryContainerIndex; }
    void SetInventoryContainerIndex(unsigned short nIndex) { m_nInventoryContainerIndex = nIndex; }
    unsigned long GetInventoryContainer() { return m_oidInventoryContainer; }
    void SetInventoryContainer(unsigned long oidContainer) { m_oidInventoryContainer = oidContainer; }
    CResRef m_cTemplateResRef;
    unsigned long m_EffectSpellId;
    BOOL m_bLightIsOn;
    BOOL m_bLightStateChanged;
    unsigned char m_nBodyBag;
    char m_aUnmapped395[0x3];
    BOOL m_bStatic;

    BOOL m_bDynamic;
    CSWPlaceableSurfaceMesh m_cSurfaceMesh;
    Quaternion m_qOrientation;
    int m_n438;
    int m_nComputerUseBonus;
    BOOL m_bIsBodyBag;
    BOOL m_bIsBodyBagVisible;
    unsigned long m_oidBodyBagCreature;
    BOOL m_bIsCorpse;

    BOOL m_bInventoryOpening;
};

#endif

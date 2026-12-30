#ifndef _ARTPLACEABLE_H_
#define _ARTPLACEABLE_H_

#include "cgameobject.h"
#include "canimbase.h"
#include "resartplaceable.h"
#include "resfsm.h"
#include "artplaceablemesh.h"

class CTriggerList;
class CCrustEffect;
class StringCallBack;
class CAurObject;

// The door actions (nwscript DOOR_ACTION_*)
#define DOOR_ACTION_OPEN                0
#define DOOR_ACTION_UNLOCK              1
#define DOOR_ACTION_BASH                2
#define DOOR_ACTION_IGNORE              3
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

///////////////////////////////////////////////////////////////////////////////
//  CArtPlaceable
//
//  A placeable object (1448 bytes): the declaration the script commands need.
///////////////////////////////////////////////////////////////////////////////

class CArtPlaceable : public CGameObject
{
public:
    CArtPlaceable();
    virtual ~CArtPlaceable();

    virtual CArtPlaceable* AsCArtPlaceable() { return this; }
    virtual CGameObject_Positional* GetCGameObject_Positional() { return &m_cPositional; }
    virtual CGameObject_SoundSource* GetCGameObject_SoundSource() { return &m_cSoundSource; }
    virtual void CreateStaticCResObject();
    virtual BOOL LabelCanActivate(BOOL bCanActivate);
    virtual void Hilite();
    virtual BOOL Load(CResGFF* pRes, CResStruct* pStruct);
    virtual BOOL Save(CResGFF* pRes, CResStruct* pStruct);
    virtual void Deactivate(BOOL bKeepActive);
    virtual void Unhilite();
    virtual CGameObject_VisualEffects* GetCGameObject_VisualEffects() { return &m_cVisualEffects; }  // PC 0x004AAFA0
    virtual CGameObject_Effects* GetCGameObject_Effects() { return &m_cEffects; }  // PC 0x004AAFB0
    virtual const CExoLocString& GetFullName() { return m_lsFullName; }  // PC 0x004AAFC0
    virtual CGameObject_AI* GetCGameObject_AI() { return &m_cAI; }  // PC 0x004AAFD0
    virtual bool HasCollisionVolume() { return m_pCdTree != NULL; }  // PC 0x004AAFE0
    virtual CAnimBase* GetAnimBase() { return &m_cAnimBase; }  // PC 0x004AAFF0
    virtual CResRef* GetScript(int nScript);
    virtual void Update();
    virtual void Activate();
    virtual void EventHandler(unsigned long nEventId, CObjectId oidCaller, CAIVariantData cData, unsigned long nCalendarDay, unsigned long nTimeOfDay);
    virtual void CreateStaticFSM();

    static void RelinquishInput();
    static CAurObject* m_pReticleGob;
    static CGameObject* m_pReticleOwner;
    static CExoString m_StringRv;
    static CArtPlaceable* m_pInputPlaceable;
    static class CInputTypeManager* m_pInputType;
    void SetPosition(const Vector& vPosition);
    BOOL SameCombatArea(CObjectId oidObject);
    const CResRef& GetConversation()
    {
        EXOASSERTMSG(m_pStaticCResObject, "CArtPlaceable::GetConversation(): m_pStaticCResObject == NULL");
        return ((CResArtPlaceable*)m_pStaticCResObject)->m_cConversation;
    }
    BOOL CanUse(int nDoorAction);
    BOOL CanUse(char* sUse);
    const CExoString& GetState();
    const CExoString& GetPreviousState();
    const CExoString& GetUse(BOOL bFirst);
    int Use(char* sUse, unsigned long oidUser, bool bForce);
    void CastSpell(int nSpellId, Vector vSourcePosition, CObjectId oidTarget, int nEffect, int nEffectParameter);
    CWalkToPoint* GetNearestWalkTo(Vector vPosition);
    BOOL LoadSurfaceMesh(const CResRef& cResRef);
    void HandleOnClick();
    void HandleOnUse();
    void AnimateCreature(CCreature* pCreature, int nUse);
    BOOL SameCombatArea(CArtPlaceable* pPlaceable);
    BOOL UpdateSubareasOnMoveTo(Vector vFrom, Vector vTo, BOOL bNoIntersect);
    BOOL GetDisableAutoUse();
    static void SpawnPowerUps(CAurObject* pObject, char* sEvent, void* pPlaceable, void* pUnused);
    static void AutoTransition(CAurObject* pObject, char* sEvent, void* pPlaceable, void* pUnused);
    CFSM& GetFSM() { return ((CResFSM*)m_pResArtPlaceable)->m_cFSM; }
    void SetLocked(BOOL bLocked) { m_bLocked = bLocked; }
    void SetTransparent(BOOL bTransparent) { m_bTransparent = bTransparent; }
    BOOL EvaluateLock(CObjectId oidOpener);
    // PC 0x004E6030
    BOOL IsAreaTransition()
    {
        BOOL bResult = m_lsAreaTransition.GetString(0) != "";
        return bResult != FALSE;
    }
    CObjectId GetOwner() { return m_oidOwner; }
    void SetIlluminated(BOOL bIlluminated) {}
    BOOL ToggleHexGridPatch(int nToggle);
    BOOL AllocPatches(int nPatches);
    class CGridPatch* GetPatch(int nPatch);
    void SetOrientation(const Vector&);

    BOOL GetIsOpen() { return strstr(((CResFSM*)m_pResArtPlaceable)->m_cFSM.GetStateTag(m_nState), "OPEN") != NULL; }
    int GetKeyItemId() { return m_nKeyItemId; }
    // PC 0x0045EB80
    Quaternion GetAuroraOrientation() { return m_cAnimBase.GetModel(ANIMBASE_MODEL_BODY)->GetOrientation(); }
    // Inferred accessor: CArea::NoPlaceablesOnLine loads the mesh before the arguments of each call.
    // Named after LoadSurfaceMesh and the lineage's GetSurfaceMesh; the member keeps its older name.
    CArtPlaceableMesh* GetSurfaceMesh() { return m_pPlaceableMesh; }
    CObjectId GetLastUsedBy() { return m_oidLastUsedBy; }
    CObjectId GetLastDisarmed() { return m_oidLastDisarmed; }
    CObjectId GetLastLockedBy() { return m_oidLastLockedBy; }
    CObjectId GetLastUnlockedBy() { return m_oidLastUnlockedBy; }

    CGameObject_Positional m_cPositional;   // +64
    CGameObject_SoundSource m_cSoundSource; // +104
    CGameObject_VisualEffects m_cVisualEffects; // +456
    CGameObject_Effects m_cEffects;         // +472
    CGameObject_Inventory m_cReserved544;   // +544, not named yet
    CAnimBase m_cAnimBase;                  // +564
    int m_nState;                           // +652
    CArtPlaceableMesh* m_pPlaceableMesh;   // +656, the walk meshes of its states
    class CGridPatch* m_pPatches;           // +660, what the placeable costs on the hex grid
    int m_nPatches;                         // +664
    unsigned char m_pReserved668[4];        // +668, not named yet
    CGameObject_AI m_cAI;                   // +672
    class CCdTree* m_pCdTree;               // +960
    CCdTree* GetCdTree() const { return m_pCdTree; }
    CObjectId m_oidLastUsedBy;              // +964
    int m_nNextUse;                         // +968, the use GetUse gives next
    CResArtPlaceable* m_pResArtPlaceable;   // +972, the state machine resource GetIsOpen reads
    CResRef m_cFSM;                         // +976, the state machine of the placeable
    BOOL m_bPowerUpsSpawned;                 // +992
    int m_nCanActivate;                     // +996, which floating image LabelCanActivate shows, or CAN_ACTIVATE_NOT_SET
    int m_nHiliteFloaty;                    // +1000
    int m_nNearestWalkTo;                   // +1004
    StringCallBack* m_pPowerUpCallBack;     // +1008
    StringCallBack* m_pTransitionCallBack;  // +1012
    int m_nNameFloaty;                      // +1016
    CResRef m_cAppearance;                  // +1020, a model in place of the one of its row
    CResRef m_cReference;                   // +1036, the model and the walk meshes in use
    CObjectId m_oidLastDamager;             // +1052
    CObjectId m_oidLastHostile;             // +1056
    CObjectId m_oidLastDisarmed;            // +1060
    CObjectId m_oidKiller;                  // +1064
    BOOL m_bDeleteOnKill;                     // +1068
    int m_nGold;                            // +1072
    unsigned long m_nUniqueId;              // +1076
    int m_nKeyItemId;                       // +1080, the item that unlocks it
    int m_nHealth;                          // +1084
    CExoLocString m_lsFullName;             // +1088
    CWalkToPoint* m_pWalkToPoint;           // +1108, the point the floating text stands at
    CGameObject_Inventory m_cInventory;     // +1112
    BOOL m_bLocked;                          // +1132
    BOOL m_bTrapped;                         // +1136
    CObjectId m_oidLastLockedBy;            // +1140
    CObjectId m_oidLastUnlockedBy;          // +1144
    CObjectId m_oidOwner;                   // +1148
    CExoString m_sSoundCue;                 // +1152
    CSoundCue m_cStateSound;                // +1164
    CExoLocString m_lsAreaTransition;       // +1256, the text of the area the placeable leads to
    CTriggerList* m_pTriggerList;           // +1276
    BOOL m_bTransparent;                     // +1280
    BOOL m_bBlocksLine;                      // +1284, a transparent placeable that stands in a tested line
    BOOL m_bFlashOnSelected;                 // +1288
    bool m_bSignalStateChange;              // +1292, Use is to signal the state it ends in
    int m_nPreviousState;                   // +1296
    bool m_bHilited;                        // +1300
    float m_fPowerUpTime;                   // +1304, the seconds until its items lie on the ground
    BOOL m_bInUseRange;                      // +1308
    Vector m_vGlowColor;                    // +1312
    int m_nGlowDirection;                   // +1324
    class CGridPatch* m_pBackupPatch;       // +1328, what the hex grid costs while the patch is off
    BOOL m_bAutoUsePending;                  // +1332, a door waits until nobody stands in it
    float m_fAutoUseTime;                   // +1336
    CSoundCue m_cLockedSound;               // +1340
    float GetDefaultAlpha() { return m_fDefaultAlpha; }
    void StoreAlpha()
    {
        if (m_cAnimBase.GetModel(ANIMBASE_MODEL_BODY))
        {
            m_fDefaultAlpha = m_cAnimBase.GetModel(ANIMBASE_MODEL_BODY)->GetModAlpha();
        }
    }
    BOOL m_bStatueEye;                       // +1432, the tag is j08p_righteye or j08p_lefteye
    float m_fDefaultAlpha;                  // +1436
    CCrustEffect* m_pCrustEffect;           // +1440
    unsigned char m_pReserved1444[4];       // +1444, not named yet
};

#endif

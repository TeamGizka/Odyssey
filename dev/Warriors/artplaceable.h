#ifndef _ARTPLACEABLE_H_
#define _ARTPLACEABLE_H_

#include "cgameobject.h"
#include "canimbase.h"
#include "resartplaceable.h"
#include "cresfsm.h"
#include "artplaceablemesh.h"

class CTriggerList;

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

    virtual void CreateStaticCResObject();
    virtual void SetInUseRange(int bInUseRange);

    static void RelinquishInput();
    void SetPosition(const Vector& vPosition);
    BOOL SameCombatArea(CObjectId oidObject);
    const CResRef& GetConversation() { EXOASSERTMSG(m_pStaticCResObject, "CArtPlaceable::GetConversation(): m_pStaticCResObject == NULL"); return ((CResArtPlaceable*)m_pStaticCResObject)->m_cConversation; }
    int CanUse(int nDoorAction);
    int CanUse(char* sUse);
    const CExoString& GetState();
    const CExoString& GetPreviousState();
    const CExoString& GetUse(int bFirst);
    int Use(char* sUse, unsigned long oidUser, int bForce);
    void CastSpell(int nSpellId, Vector vSourcePosition, CObjectId oidTarget, int nEffect, int nEffectParameter);
    CWalkToPoint* GetNearestWalkTo(Vector vPosition);
    void SetLocked(BOOL bLocked) { m_bLocked = bLocked; }
    BOOL EvaluateLock(CObjectId oidOpener);
    BOOL IsAreaTransition();
    CObjectId GetOwner() { return m_oidOwner; }
    void SetIlluminated(BOOL bIlluminated) {}
    int ToggleHexGridPatch(int nToggle);
    BOOL AllocPatches(int nPatches);
    class CGridPatch* GetPatch(int nPatch);

    BOOL GetIsOpen() { return strstr(((CResFSM*)m_pResArtPlaceable)->m_cFSM.GetStateTag(m_nState), "OPEN") != NULL; }
    int GetKeyItemId() { return m_nKeyItemId; }
    CObjectId GetLastUsedBy() { return m_oidLastUsedBy; }
    CObjectId GetLastDisarmed() { return m_oidLastDisarmed; }
    CObjectId GetLastLockedBy() { return m_oidLastLockedBy; }
    CObjectId GetLastUnlockedBy() { return m_oidLastUnlockedBy; }

    CGameObject_Positional m_cPositional;   // +64
    unsigned char m_pReserved104[460];      // +104, not named yet
    CAnimBase m_cAnimBase;                  // +564
    int m_nState;                           // +652
    CArtPlaceableMesh* m_pPlaceableMesh;   // +656, the walk meshes of its states
    unsigned char m_pReserved660[300];      // +660, not named yet
    class CCdTree* m_pCdTree;               // +960
    CObjectId m_oidLastUsedBy;              // +964
    unsigned char m_pReserved968[4];        // +968, not named yet
    CResArtPlaceable* m_pResArtPlaceable;   // +972, the state machine resource GetIsOpen reads
    unsigned char m_pReserved976[84];       // +976, not named yet
    CObjectId m_oidLastDisarmed;            // +1060
    unsigned char m_pReserved1064[8];       // +1064, not named yet
    int m_nGold;                            // +1072
    unsigned int m_nUniqueId;               // +1076
    int m_nKeyItemId;                       // +1080, the item that unlocks it
    int m_nHealth;                          // +1084
    unsigned char m_pReserved1088[20];      // +1088, not named yet
    CWalkToPoint* m_pWalkToPoint;           // +1108, the point the floating text stands at
    unsigned char m_pReserved1112[20];      // +1112, not named yet
    int m_bLocked;                          // +1132
    int m_bTrapped;                         // +1136
    CObjectId m_oidLastLockedBy;            // +1140
    CObjectId m_oidLastUnlockedBy;          // +1144
    CObjectId m_oidOwner;                   // +1148
    unsigned char m_pReserved1152[104];     // +1152, not named yet
    CExoLocString m_lsAreaTransition;       // +1256, the text of the area the placeable leads to
    CTriggerList* m_pTriggerList;           // +1276
    int m_bTransparent;                     // +1280
    int m_bBlocksLine;                      // +1284, a transparent placeable that stands in a tested line
    unsigned char m_pReserved1288[20];      // +1288, not named yet
    int m_bInUseRange;                      // +1308
    unsigned char m_pReserved1312[136];     // +1312, not named yet
};

#endif

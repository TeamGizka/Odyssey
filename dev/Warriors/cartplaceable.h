#ifndef _CARTPLACEABLE_H_
#define _CARTPLACEABLE_H_

#include "cgameobject.h"
#include "canimbase.h"
#include "resartplaceable.h"
#include "cresfsm.h"

// The door actions (nwscript DOOR_ACTION_*)
#define DOOR_ACTION_OPEN                0
#define DOOR_ACTION_UNLOCK              1
#define DOOR_ACTION_BASH                2
#define DOOR_ACTION_IGNORE              3

///////////////////////////////////////////////////////////////////////////////
//  CWalkToPoint
//
//  A point of a placeable a creature walks to before it uses it.
///////////////////////////////////////////////////////////////////////////////

class CWalkToPoint
{
public:
    Vector GetWorldPosition(Vector vPosition, Quaternion qOrientation);
};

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

    static void RelinquishInput();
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
    CObjectId GetOwner() { return m_oidOwner; }
    void SetIlluminated(BOOL bIlluminated) {}
    int ToggleHexGridPatch(int nToggle);

    BOOL GetIsOpen() { return strstr(((CResFSM*)m_pResArtPlaceable)->m_cFSM.GetStateTag(m_nState), "OPEN") != NULL; }
    int GetKeyItemId() { return m_nKeyItemId; }
    CObjectId GetLastUsedBy() { return m_oidLastUsedBy; }
    CObjectId GetLastDisarmed() { return m_oidLastDisarmed; }
    CObjectId GetLastLockedBy() { return m_oidLastLockedBy; }
    CObjectId GetLastUnlockedBy() { return m_oidLastUnlockedBy; }

    unsigned char m_pReserved64[500];       // +64, not named yet
    CAnimBase m_cAnimBase;                  // +564
    int m_nState;                           // +652
    unsigned char m_pReserved656[308];      // +656, not named yet
    CObjectId m_oidLastUsedBy;              // +964
    unsigned char m_pReserved968[4];        // +968, not named yet
    CResArtPlaceable* m_pResArtPlaceable;   // +972, the state machine resource GetIsOpen reads
    unsigned char m_pReserved976[84];       // +976, not named yet
    CObjectId m_oidLastDisarmed;            // +1060
    unsigned char m_pReserved1064[8];       // +1064, not named yet
    int m_nGold;                            // +1072
    unsigned int m_nUniqueId;               // +1076
    int m_nKeyItemId;                       // +1080, the item that unlocks it
    unsigned char m_pReserved1084[48];      // +1084, not named yet
    int m_bLocked;                          // +1132
    unsigned char m_pReserved1136[4];       // +1136, not named yet
    CObjectId m_oidLastLockedBy;            // +1140
    CObjectId m_oidLastUnlockedBy;          // +1144
    CObjectId m_oidOwner;                   // +1148
    unsigned char m_pReserved1152[128];     // +1152, not named yet
    int m_bTransparent;                     // +1280
    unsigned char m_pReserved1284[24];      // +1284, not named yet
    int m_bInUseRange;                      // +1308
    unsigned char m_pReserved1312[136];     // +1312, not named yet
};

#endif

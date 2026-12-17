#ifndef _CTRIGGER_H_
#define _CTRIGGER_H_

#include "exobase.h"
#include "cobjectid.h"
#include "cgameobject.h"
#include "crestrigger.h"
#include "crandomrewards.h"
#include "ctriggergeometry.h"

class CTrigger;

///////////////////////////////////////////////////////////////////////////////
//  CCombatAreaInfo
//
//  The combat state of a combat area trigger (164 bytes): the declaration the
//  creature needs.
///////////////////////////////////////////////////////////////////////////////

class CCombatAreaInfo
{
public:
    CObjectId GetParticipant(int nIndex);
    void StopSubCombat();
    void SetActive(int bActive);
    void SetExitable(int bExitable);
    void AddParticipant(const CObjectId& oidParticipant);
    void RemoveParticipant(const CObjectId& oidParticipant);
    void SetCombatOverride(int nOverride);

    int m_bActive;                          // +0
    unsigned char m_pReserved4[4];          // +4, not named yet
    int m_bEnterable;                       // +8
    int m_bExitable;                        // +12
    int m_bInvulnerable;                    // +16
    int m_bCutsceneMode;                    // +20
    unsigned char m_pReserved24[4]; int m_nCombatOverride; unsigned char m_pReserved32[8]; // +24, +28, +32 not named yet
    CExoArrayList<CObjectId> m_lParticipants; // +40
    unsigned char m_pReserved52[32];        // +52, not named yet
    float m_fInitialCameraAngle;            // +84
    CRandomRewards m_cRandomRewards;        // +88
    unsigned char m_pReserved156[8];        // +156, not named yet
};

///////////////////////////////////////////////////////////////////////////////
//  CTrigger
//
//  A trigger of an area (448 bytes): the declaration the creature needs.
///////////////////////////////////////////////////////////////////////////////

class CTrigger : public CGameObject
{
public:
    CTrigger();

    virtual void CreateStaticCResObject();

    BOOL IsEnterable(const CObjectId& oidObject);
    BOOL IsExitable(const CObjectId& oidObject);
    BOOL GetIsAreaTransition();
    CRandomRewards* GetRandomRewards();

    CObjectId GetLastEntered() { return m_oidLastEntered; }
    CObjectId GetLastExited() { return m_oidLastExited; }
    CObjectId GetLastDisarmed() { return m_oidLastDisarmed; }
    BOOL InTrigger(const Vector& vPosition) { return IsActive() && m_cGeometry.InTrigger(vPosition); }

    unsigned char m_pReserved64[328];       // +64, not named yet
    CObjectId m_oidLastEntered;             // +392
    CObjectId m_oidLastExited;              // +396
    CObjectId m_oidLastDisarmed;            // +400
    unsigned char m_pReserved404[4];        // +404, not named yet
    CTriggerGeometry m_cGeometry;           // +408
    CCombatAreaInfo* m_pCombatAreaInfo;     // +440
    unsigned char m_pReserved444[4];        // +444, not named yet
};

///////////////////////////////////////////////////////////////////////////////
//  CTriggerList
//
//  The triggers an object stands in: the declaration the creature needs.
///////////////////////////////////////////////////////////////////////////////

class CTriggerList
{
public:
    CTriggerList(CObjectId oidCurrentTrigger = CObjectId()) : m_oidCurrentTrigger(oidCurrentTrigger) {}

    CObjectId GetTriggerAtIndex(int nIndex);
    int HandleSubAreaStateChanges(CExoArrayList<CObjectId>* plSubAreas, CExoArrayList<CObjectId>* plPrevious);
    void SetTriggers(CExoArrayList<CObjectId> lTriggers) { m_lTriggers = lTriggers; }
    CTrigger* GetCombatArea(int nIndex, int bActiveOnly);
    BOOL IsInCombatAreaCutsceneMode(int bCheckAll);
    BOOL IsInCombatArea(int bActiveOnly); int GetCombatAreaCount(int bActiveOnly);

    CExoArrayList<CObjectId> m_lTriggers;   // +0
    CObjectId m_oidCurrentTrigger;          // +12
};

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
inline BOOL CTrigger::GetIsAreaTransition() { EXOASSERTMSG(m_pStaticCResObject, "CTrigger::GetIsAreaTransition() Static CResObject NULL"); return ((CResTrigger*)m_pStaticCResObject)->m_bAreaTransition; }

#endif

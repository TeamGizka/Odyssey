#ifndef _CTRIGGER_H_
#define _CTRIGGER_H_

#include "exobase.h"
#include "cobjectid.h"
#include "cgameobject.h"
#include "crestrigger.h"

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

    int m_bActive;                          // +0
    unsigned char m_pReserved4[36];         // +4, not named yet
    CExoArrayList<CObjectId> m_lParticipants; // +40
    unsigned char m_pReserved52[32];        // +52, not named yet
    float m_fInitialCameraAngle;            // +84
    unsigned char m_pReserved88[76];        // +88, not named yet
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
    BOOL InTrigger(const Vector& vPosition);
    BOOL GetIsAreaTransition();

    unsigned char m_pReserved64[376];       // +64, not named yet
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
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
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

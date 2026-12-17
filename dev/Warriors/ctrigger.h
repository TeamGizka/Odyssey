#ifndef _CTRIGGER_H_
#define _CTRIGGER_H_

#include "exobase.h"
#include "cobjectid.h"

class CTrigger;

///////////////////////////////////////////////////////////////////////////////
//  CTriggerList
//
//  The triggers of an area: the declaration the creature needs.
///////////////////////////////////////////////////////////////////////////////

class CTriggerList
{
public:
    CTriggerList(CObjectId oidCurrentTrigger = CObjectId()) : m_oidCurrentTrigger(oidCurrentTrigger) {}

    BOOL IsInCombatAreaCutsceneMode(int bCheckAll);

    CExoArrayList<CTrigger*> m_lTriggers;   // +0
    CObjectId m_oidCurrentTrigger;          // +12
};

#endif

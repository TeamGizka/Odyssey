#ifndef _CFORCEDACTION_H_
#define _CFORCEDACTION_H_

#include "exobase.h"
#include "../Math3D/math3d.h"

class CResGFF;
class CResStruct;

///////////////////////////////////////////////////////////////////////////////
//  CForcedAction
//
//  An action forced on an object by an event (28 bytes): the declaration the
//  AI master needs.
///////////////////////////////////////////////////////////////////////////////

class CForcedAction
{
public:
    CForcedAction();

    Vector GetTargetLocation() { return m_vTargetLocation; }
    BOOL SaveForcedAction(CResGFF* pRes, CResStruct* pStruct);
    BOOL LoadForcedAction(CResGFF* pRes, CResStruct* pStruct);

    unsigned long m_nActionId;              // +0
    unsigned short m_nGroupId;              // +4
    unsigned long m_oidTargetArea;          // +8
    Vector m_vTargetLocation;               // +12
    unsigned long m_oidTargetObject;        // +24
};

#endif

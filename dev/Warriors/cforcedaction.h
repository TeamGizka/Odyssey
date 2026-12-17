#ifndef _CFORCEDACTION_H_
#define _CFORCEDACTION_H_

#include "exobase.h"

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

    BOOL SaveForcedAction(CResGFF* pRes, CResStruct* pStruct);
    BOOL LoadForcedAction(CResGFF* pRes, CResStruct* pStruct);

    unsigned char m_pReserved0[28];         // +0, not named yet
};

#endif

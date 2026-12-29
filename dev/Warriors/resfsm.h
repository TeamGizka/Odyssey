#ifndef _RESFSM_H_
#define _RESFSM_H_

#include "exobase.h"
#include "cresstaticfile.h"
#include "fsm.h"

///////////////////////////////////////////////////////////////////////////////
//  CResFSM
//
//  The state machine resource of a placeable.
///////////////////////////////////////////////////////////////////////////////

class CResFSM : public CResStaticFile
{
public:
    virtual BOOL ParseFile(void* pData);

    CFSM m_cFSM;                            // +160
};

#endif

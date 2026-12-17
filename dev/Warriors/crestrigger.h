#ifndef _CRESTRIGGER_H_
#define _CRESTRIGGER_H_

#include "cresstaticfile.h"

///////////////////////////////////////////////////////////////////////////////
//  CResTrigger
//
//  The template resource of a trigger: the declaration the creature needs.
///////////////////////////////////////////////////////////////////////////////

class CResTrigger : public CResStaticFile
{
public:
    CResTrigger();
    virtual ~CResTrigger();

    virtual BOOL ParseFile(void* pData);

    unsigned char m_pReserved160[8];        // +160, not named yet
    int m_bAreaTransition;                  // +168
};

#endif

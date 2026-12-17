#ifndef _CSOUNDOBJECT_H_
#define _CSOUNDOBJECT_H_

#include "cgameobject.h"

///////////////////////////////////////////////////////////////////////////////
//  CSoundObject
//
//  A sound object (576 bytes): the declaration the object storage needs.
///////////////////////////////////////////////////////////////////////////////

class CSoundObject : public CGameObject
{
public:
    CSoundObject();

    virtual void CreateStaticCResObject();

    unsigned char m_pReserved64[512];       // +64, not named yet
};

#endif

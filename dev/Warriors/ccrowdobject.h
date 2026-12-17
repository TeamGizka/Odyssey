#ifndef _CCROWDOBJECT_H_
#define _CCROWDOBJECT_H_

#include "cgameobject.h"

///////////////////////////////////////////////////////////////////////////////
//  CCrowdObject
//
//  A crowd (8032 bytes): the declaration the object storage needs.
///////////////////////////////////////////////////////////////////////////////

class CCrowdObject : public CGameObject
{
public:
    CCrowdObject();

    virtual void CreateStaticCResObject();

    unsigned char m_pReserved64[7968];       // +64, not named yet
};

#endif

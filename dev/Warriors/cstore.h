#ifndef _CSTORE_H_
#define _CSTORE_H_

#include "cgameobject.h"

///////////////////////////////////////////////////////////////////////////////
//  CStore
//
//  A store (156 bytes): the declaration the object storage needs.
///////////////////////////////////////////////////////////////////////////////

class CStore : public CGameObject
{
public:
    CStore();

    virtual void CreateStaticCResObject();

    unsigned char m_pReserved64[92];       // +64, not named yet
};

#endif

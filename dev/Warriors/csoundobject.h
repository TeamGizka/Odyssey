#ifndef _CSOUNDOBJECT_H_
#define _CSOUNDOBJECT_H_

#include "cgameobject.h"

///////////////////////////////////////////////////////////////////////////////
//  CSoundObject
//
//  A sound placed in an area (576 bytes): the declaration the script
//  commands need. Activating the object plays its sounds.
///////////////////////////////////////////////////////////////////////////////

class CSoundObject : public CGameObject
{
public:
    CSoundObject();

    virtual void CreateStaticCResObject();
    virtual void Activate();

    void Stop();
    void SetPosition(const Vector& vPosition);

    unsigned char m_pReserved64[512];       // +64, not named yet
};

#endif

#ifndef _CWAYPOINT_H_
#define _CWAYPOINT_H_

#include "cgameobject.h"

///////////////////////////////////////////////////////////////////////////////
//  CWaypoint
//
//  A waypoint (136 bytes): the declaration the object storage needs.
///////////////////////////////////////////////////////////////////////////////

class CWaypoint : public CGameObject
{
public:
    CWaypoint();

    virtual void CreateStaticCResObject();

    unsigned char m_pReserved64[72];       // +64, not named yet
};

#endif

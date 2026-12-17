#ifndef _CCAMERAWAYPOINT_H_
#define _CCAMERAWAYPOINT_H_

#include "cgameobject.h"

///////////////////////////////////////////////////////////////////////////////
//  CCameraWaypoint
//
//  A camera waypoint (112 bytes): the declaration the object storage needs.
///////////////////////////////////////////////////////////////////////////////

class CCameraWaypoint : public CGameObject
{
public:
    CCameraWaypoint();

    virtual void CreateStaticCResObject();

    unsigned char m_pReserved64[48];       // +64, not named yet
};

#endif

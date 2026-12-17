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

    unsigned char m_pReserved64[24];       // +64, not named yet
    Vector m_vOrientation;                 // +88
    unsigned char m_pReserved100[12];      // +100, not named yet
};

#endif

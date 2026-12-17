#ifndef _CRESWAYPOINT_H_
#define _CRESWAYPOINT_H_

#include "cresstaticfile.h"

///////////////////////////////////////////////////////////////////////////////
//  CResWaypoint
//
//  The template resource of a waypoint (WAY).
///////////////////////////////////////////////////////////////////////////////

class CResWaypoint : public CResStaticFile
{
public:
    CResWaypoint() {}
    virtual ~CResWaypoint() {}
    virtual BOOL ParseFile(void* pData);
};

#endif

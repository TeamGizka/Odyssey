#ifndef _CRESWAYPOINT_H_
#define _CRESWAYPOINT_H_

#include "cresstaticfile.h"

//
//
//
//
//

class CResWaypoint : public CResStaticFile
{
public:


    virtual BOOL ParseFile(void* pData);
};

#endif

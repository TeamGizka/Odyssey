#ifndef _CRESPROJECTILE_H_
#define _CRESPROJECTILE_H_

#include "cresstaticfile.h"

///////////////////////////////////////////////////////////////////////////////
//  CResProjectile
//
//  The template resource of a projectile.
///////////////////////////////////////////////////////////////////////////////

class CResProjectile : public CResStaticFile
{
public:
    virtual BOOL ParseFile(void* pData);
};

#endif

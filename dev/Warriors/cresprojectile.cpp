///////////////////////////////////////////////////////////////////////////////
//  cresprojectile.cpp
//
//  The template resource of a projectile.
///////////////////////////////////////////////////////////////////////////////

#include "cresprojectile.h"

BOOL CResProjectile::ParseFile(void* pData)
{
    CResStruct cTopLevel;
    if (!m_bLoaded)
        return FALSE;
    return GetTopLevelStruct(&cTopLevel) != FALSE;
}
